#include "app/Window.h"
#include "app/Input.h"
#include "geometry/MeshData.h"
#include "geometry/Primitives.h"
#include "render/Mesh.h"
#include "render/Shader.h"
#include "world/Camera.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <algorithm>

int main()
{
    try {
        maze::Window window(1280, 720, "Maze3D");
        maze::Input input(window.handle());

        maze::Shader shader(std::string(MAZE_ASSET_DIR) + "/shaders/basic.vert",
            std::string(MAZE_ASSET_DIR) + "/shaders/basic.frag");

        maze::Mesh cube(maze::makeCube(1.0f));
        maze::Camera camera({ 0.0f, 0.0f, 0.0f });

        constexpr float kMouseSensitivity = 0.1f;     // degrees per pixel
        constexpr float kMoveSpeed = 3.0f;            // world units (= grid cells) per second
        constexpr float kMaxFrameTime = 0.05f;        // seconds; clamp so a stall doesn't teleport you

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.02f, 0.02f, 0.03f, 1.0f); // GL is a state machine: set once, it stays

        double lastTime = glfwGetTime();
        while (!window.shouldClose()) {

            // --- Delta time ---
            const double timeNow = glfwGetTime();
            const float deltaTime = std::min(static_cast<float>(timeNow - lastTime), kMaxFrameTime);
            lastTime = timeNow;

            input.update();

            if (input.isKeyDown(GLFW_KEY_ESCAPE)) {
                window.requestClose();
            }

            // --- Look ---
            const glm::vec2 d = input.mouseDelta() * kMouseSensitivity;
            camera.rotate(d.x, -d.y);                  // minus: screen Y grows DOWN, pitch grows UP

            // --- Move ---
            glm::vec3 movement{ 0.0f };
            if (input.isKeyDown(GLFW_KEY_W)) movement += camera.flatForward();
            if (input.isKeyDown(GLFW_KEY_S)) movement -= camera.flatForward();
            if (input.isKeyDown(GLFW_KEY_D)) movement += camera.flatRight();
            if (input.isKeyDown(GLFW_KEY_A)) movement -= camera.flatRight();

            if (glm::dot(movement, movement) > 0.0f) { // only non zero movement
                camera.position += glm::normalize(movement) * kMoveSpeed * deltaTime; // normalise to prevent diagonal movement being faster
            }

            const auto frameBuffer = window.framebufferSize();
            if (frameBuffer.width == 0 || frameBuffer.height == 0) { window.pollEvents(); continue; }
            glViewport(0, 0, frameBuffer.width, frameBuffer.height);

            const float aspect = static_cast<float>(frameBuffer.width) / static_cast<float>(frameBuffer.height);
            const glm::mat4 viewProj = camera.projectionMatrix(aspect) * camera.viewMatrix();

            const float time = static_cast<float>(glfwGetTime());
            glm::mat4 model = glm::translate(glm::mat4(1.0f), { 0.0f, 0.0f, -3.0f });
            //model = glm::rotate(model, time * 0.7f, glm::normalize(glm::vec3{ 1.0f, 1.0f, 0.0f }));

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // draw into the back buffer
            shader.use();
            shader.setMat4("uViewProjection", viewProj);
            shader.setMat4("uModel", model);
            cube.draw();
            window.swapBuffers();         // show it
            window.pollEvents();          // process OS events (input, close button)
        }
    }
    catch (const std::exception& e) {
        std::fprintf(stderr, "Fatal error: %s\n", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
