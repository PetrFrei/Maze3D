#include "app/Application.h"
#include "core/MazeSearch.h"
#include "geometry/MazeMeshBuilder.h"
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

namespace maze {

    namespace {
        constexpr float kMouseSensitivity = 0.1f;   // degrees per pixel
        constexpr float kMoveSpeed = 3.0f;   // world units (= cells) per second
        constexpr float kMaxFrameTime = 0.05f;  // seconds; clamp so a stall doesn't teleport you
        constexpr float kWallHeight = 1.0f;
        constexpr float kEyeHeight = 0.5f;
        constexpr float kPlayerRadius = 0.2f;   // must be well above the camera's near plane (0.05)

        // Base colour of each mesh, as it looks in full light.
        constexpr glm::vec3 kWallColor{ 0.75f, 0.45f, 0.30f };      // brick
        constexpr glm::vec3 kFloorColor{ 0.45f, 0.42f, 0.38f };     // stone
        constexpr glm::vec3 kCeilingColor{ 0.30f, 0.32f, 0.40f };   // cold, darker stone

        // The colour of thick fog, and of the background where nothing is drawn.
        // One constant for both, so there is no visible edge between them.
        constexpr glm::vec3 kFogColor{ 0.02f, 0.02f, 0.03f };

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

        std::string assetPath(const char* relative)
        {
            return std::string(MAZE_ASSET_DIR) + "/" + relative;
        }
    } // namespace

    Application::Application(const MazeConfig& mazeConfig)
        : m_window(1280, 720, "Maze3D")
        , m_input(m_window.handle())
        , m_shader(assetPath("shaders/basic.vert"), assetPath("shaders/basic.frag"))
        , m_maze(createMaze(mazeConfig))
        , m_exit(findFarthestCell(m_maze, kStartRoom))
        , m_walls(buildWallMesh(m_maze, kWallHeight))
        , m_floor(buildFloorMesh(m_maze))
        , m_ceiling(buildCeilingMesh(m_maze, kWallHeight))
        , m_camera(createCamera(m_maze, kStartRoom))
    {
        printMap(m_maze, kStartRoom, m_exit);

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
                m_maze, { m_camera.position.x, m_camera.position.z }, { step.x, step.z }, kPlayerRadius);
            m_camera.position.x = position.x;
            m_camera.position.z = position.y;
        }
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

        // A uniform keeps its value until it is set again, so each colour goes before its draw.
        m_shader.setVec3("uBaseColor", kWallColor);
        m_walls.draw();
        m_shader.setVec3("uBaseColor", kFloorColor);
        m_floor.draw();
        m_shader.setVec3("uBaseColor", kCeilingColor);
        m_ceiling.draw();
    }

} // namespace maze