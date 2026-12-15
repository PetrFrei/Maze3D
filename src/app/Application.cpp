#include "app/Application.h"
#include "core/MazeSearch.h"
#include "core/Random.h"
#include "geometry/MazeMeshBuilder.h"
#include "geometry/Primitives.h"
#include "world/Collision.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/geometric.hpp>
#include <glm/mat4x4.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

namespace maze {

    namespace {
        constexpr float kMouseSensitivity = 0.1f;   // degrees per pixel
        constexpr float kMoveSpeed = 3.0f;   // world units (= cells) per second
        constexpr float kMaxFrameTime = 0.05f;  // seconds; clamp so a stall doesn't teleport you
        constexpr float kWallHeight = 1.0f;
        constexpr float kEyeHeight = 0.5f;
        constexpr float kPlayerRadius = 0.2f;   // must be well above the camera's near plane (0.05)

        constexpr int kTextureUnit = 0;   // one texture per draw call, so one unit is enough

        // The colour of thick fog, and of the background where nothing is drawn.
        // One constant for both, so there is no visible edge between them.
        constexpr glm::vec3 kFogColor{ 0.02f, 0.02f, 0.03f };

        // The exit square glows green and pulses, so it reads as "go here" even in the dark.
        constexpr glm::vec3 kExitGlow{ 0.15f, 0.9f, 0.35f };
        constexpr double    kExitPulsesPerSecond = 0.8;
        constexpr double    kTwoPi = 6.283185307179586;

        // Reaching the exit fades the screen to white, swaps the maze, then fades back.
        constexpr glm::vec3 kFadeColor{ 1.0f, 1.0f, 1.0f };
        constexpr float     kFadeSeconds = 0.8f;   // each way

        // What resolveMovement relies on. Checked here, where the numbers are chosen.
        static_assert(kPlayerRadius < 0.5f, "the player must fit in a corridor");
        static_assert(kMoveSpeed * kMaxFrameTime < 1.0f, "one step must not jump over a wall");

        /// Prints the seed, so that a maze can be replayed with --seed.
        Maze createMaze(const MazeConfig& config)
        {
            std::cout << "Maze seed: " << config.seed << '\n';
            return generateMaze(config);
        }

        /// Prints the maze with S on the start and E on the exit.
        void printMap(const Maze& maze, GridPos start, GridPos exit)
        {
            std::string text = toText(maze);
            const auto charAt = [&](GridPos p) -> char& {
                // + 1: every line of the text ends with '\n'
                return text[static_cast<std::size_t>(p.y * (maze.width() + 1) + p.x)];
            };
            charAt(start) = 'S';
            charAt(exit) = 'E';
            std::cout << text << std::endl;
        }

        /// A camera in the middle of the given square, looking down an open corridor.
        Camera createCamera(const Maze& maze, GridPos start)
        {
            const glm::vec3 position{
                static_cast<float>(start.x) + 0.5f,
                kEyeHeight,
                static_cast<float>(start.y) + 0.5f };   // grid y is world z

            // The reverse of flatForward() = (cos yaw, 0, sin yaw).
            const GridPos direction = findOpenDirection(maze, start);
            const float yaw = std::atan2(static_cast<float>(direction.y), static_cast<float>(direction.x));
            return Camera(position, glm::degrees(yaw));
        }

        /// The square the player stands on. floor, not a cast: a cast rounds towards zero.
        GridPos cellOf(const glm::vec3& position)
        {
            return { static_cast<int>(std::floor(position.x)), static_cast<int>(std::floor(position.z)) };
        }

        std::string assetPath(const char* relative)
        {
            return std::string(MAZE_ASSET_DIR) + "/" + relative;
        }
    } // namespace

    Application::Level Application::buildLevel(const MazeConfig& config)
    {
        Maze maze = createMaze(config);
        const GridPos exit = findFarthestCell(maze, kStartRoom);
        printMap(maze, kStartRoom, exit);

        // The meshes are built first: once maze is moved into the Level, it is empty.
        Mesh walls(buildWallMesh(maze, kWallHeight));
        Mesh floor(buildFloorMesh(maze));
        Mesh ceiling(buildCeilingMesh(maze, kWallHeight));
        Mesh exitMarker(buildExitMarkerMesh(exit));
        Minimap minimap(maze, exit);
        return Level{ std::move(maze), exit, std::move(walls), std::move(floor),
                      std::move(ceiling), std::move(exitMarker), std::move(minimap) };
    }

    Application::Application(const MazeConfig& mazeConfig)
        : m_window(1280, 720, "Maze3D")
        , m_input(m_window.handle())
        , m_shader(assetPath("shaders/basic.vert"), assetPath("shaders/basic.frag"))
        , m_overlayShader(assetPath("shaders/overlay.vert"), assetPath("shaders/overlay.frag"))
        , m_wallTexture(assetPath("textures/wall.jpg"))
        , m_floorTexture(assetPath("textures/floor.jpg"))
        , m_ceilingTexture(assetPath("textures/ceiling.jpg"))
        , m_screenQuad(makeQuad())
        , m_mazeConfig(mazeConfig)
        , m_level(buildLevel(m_mazeConfig))
        , m_camera(createCamera(m_level.maze, kStartRoom))
        , m_transition(kFadeSeconds)
    {
        // The context exists by now (m_window was built first), so GL calls are safe.
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);   // GL defaults: cull GL_BACK, front = counter-clockwise
        glClearColor(kFogColor.r, kFogColor.g, kFogColor.b, 1.0f);
    }

    void Application::run()
    {
        double lastTime = glfwGetTime();
        while (!m_window.shouldClose()) {
            const double timeNow = glfwGetTime();
            const float deltaTime = std::min(static_cast<float>(timeNow - lastTime), kMaxFrameTime);
            lastTime = timeNow;

            m_window.pollEvents();   // gather OS events
            m_input.update();        // snapshot them
            update(deltaTime);       // simulate

            const auto fb = m_window.framebufferSize();
            if (fb.width == 0 || fb.height == 0) {
                continue;            // minimised
            }
            render(fb.width, fb.height);  // draw into the back buffer
            m_window.swapBuffers();       // show it
        }
    }

    void Application::update(float deltaTime)
    {
        if (m_input.isKeyDown(GLFW_KEY_ESCAPE)) {
            m_window.requestClose();
        }

        // M toggles the map. Only on the frame the key goes down: checking "is it down" alone
        // would flip it every frame for as long as the key is held.
        const bool minimapKeyDown = m_input.isKeyDown(GLFW_KEY_M);
        if (minimapKeyDown && !m_minimapKeyWasDown) {
            m_showMinimap = !m_showMinimap;
        }
        m_minimapKeyWasDown = minimapKeyDown;

        // --- Look ---
        const glm::vec2 d = m_input.mouseDelta() * kMouseSensitivity;
        m_camera.rotate(d.x, -d.y);  // minus: screen Y grows down, pitch grows up

        // --- Move ---
        glm::vec3 movement{ 0.0f };
        if (m_input.isKeyDown(GLFW_KEY_W)) movement += m_camera.flatForward();
        if (m_input.isKeyDown(GLFW_KEY_S)) movement -= m_camera.flatForward();
        if (m_input.isKeyDown(GLFW_KEY_D)) movement += m_camera.flatRight();
        if (m_input.isKeyDown(GLFW_KEY_A)) movement -= m_camera.flatRight();

        if (glm::dot(movement, movement) > 0.0f) {
            const glm::vec3 step = glm::normalize(movement) * kMoveSpeed * deltaTime;

            // Collision is 2D, on the ground: world x and z. The eye height never changes.
            const glm::vec2 position = resolveMovement(
                m_level.maze, { m_camera.position.x, m_camera.position.z }, { step.x, step.z }, kPlayerRadius);
            m_camera.position.x = position.x;
            m_camera.position.z = position.y;
        }

        // --- Exit ---
        if (m_transition.isPlaying() && cellOf(m_camera.position) == m_level.exit) {
            std::cout << "You found the exit!\n";
            m_transition.start();
        }
        if (m_transition.update(deltaTime)) {
            startNewMaze();   // the screen is fully covered right now, so the swap isn't seen
        }
    }

    void Application::startNewMaze()
    {
        m_mazeConfig.seed = randomSeed();          // same size, different maze
        m_level = buildLevel(m_mazeConfig);        // the old level's GPU buffers are freed here
        m_camera = createCamera(m_level.maze, kStartRoom);
    }

    void Application::render(int framebufferWidth, int framebufferHeight)
    {
        glViewport(0, 0, framebufferWidth, framebufferHeight);

        const float aspect = static_cast<float>(framebufferWidth) / static_cast<float>(framebufferHeight);
        const glm::mat4 viewProj = m_camera.projectionMatrix(aspect) * m_camera.viewMatrix();
        const glm::mat4 model{ 1.0f };   // identity: the maze meshes are already in world space

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        m_shader.use();
        m_shader.setMat4("uViewProjection", viewProj);
        m_shader.setMat4("uModel", model);
        m_shader.setVec3("uLightPosition", m_camera.position);   // the player carries the torch
        m_shader.setVec3("uFogColor", kFogColor);
        m_shader.setVec3("uEmission", glm::vec3{ 0.0f });   // nothing glows but the exit

        m_shader.setInt("uTexture", kTextureUnit);

        // A texture stays bound until another one replaces it, so each bind goes before its draw.
        m_wallTexture.bind(kTextureUnit);
        m_level.walls.draw();
        m_floorTexture.bind(kTextureUnit);
        m_level.floor.draw();
        m_ceilingTexture.bind(kTextureUnit);
        m_level.ceiling.draw();

        // The marker shows the floor's texture underneath its glow, so it looks like a lit floor tile.
        // The time stays a double until after fmod: a float would lose the fraction after hours.
        const double phase = std::fmod(glfwGetTime() * kExitPulsesPerSecond, 1.0);
        const float pulse = 0.75f + 0.25f * static_cast<float>(std::sin(phase * kTwoPi));   // 0.5 .. 1.0
        m_floorTexture.bind(kTextureUnit);
        m_shader.setVec3("uEmission", kExitGlow * pulse);
        m_level.exitMarker.draw();

        if (m_showMinimap) {
            m_level.minimap.draw(m_overlayShader, framebufferWidth, framebufferHeight,
                                 { m_camera.position.x, m_camera.position.z }, m_camera.yawDeg);
        }

        // Last, so the fade covers the map too.
        const float coverage = m_transition.coverage();
        if (coverage > 0.0f) {
            renderOverlay(coverage);
        }
    }

    void Application::renderOverlay(float coverage)
    {
        // Drawn last, over everything: the depth test would compare it with the maze, so it is off.
        // Blending mixes it into what is already on screen:
        //     result = overlay * alpha + screen * (1 - alpha)
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        m_overlayShader.use();
        m_overlayShader.setMat4("uTransform", glm::mat4{ 1.0f });   // the quad is already in NDC
        m_overlayShader.setVec3("uColor", kFadeColor);
        m_overlayShader.setFloat("uAlpha", coverage);
        m_screenQuad.draw();

        // Back to what the maze expects next frame.
        glDisable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);
    }

} // namespace maze