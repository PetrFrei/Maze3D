#include "app/Window.h"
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

int main()
{
    try {
        maze::Window window(1280, 720, "Maze3D");

        maze::Shader shader(std::string(MAZE_ASSET_DIR) + "/shaders/basic.vert",
            std::string(MAZE_ASSET_DIR) + "/shaders/basic.frag");

        maze::Mesh cube(maze::makeCube(1.0f));
        maze::Camera camera({ 0.0f, 0.0f, 0.0f });

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.02f, 0.02f, 0.03f, 1.0f); // GL is a state machine: set once, it stays
        while (!window.shouldClose()) {
            if (window.isKeyDown(GLFW_KEY_ESCAPE)) {
                window.requestClose();
            }

            const auto frameBuffer = window.framebufferSize();
            if (frameBuffer.width == 0 || frameBuffer.height == 0) { window.pollEvents(); continue; }
            glViewport(0, 0, frameBuffer.width, frameBuffer.height);

            const float aspect = static_cast<float>(frameBuffer.width) / static_cast<float>(frameBuffer.height);
            const glm::mat4 viewProj = camera.projectionMatrix(aspect) * camera.viewMatrix();

            const float time = static_cast<float>(glfwGetTime());
            glm::mat4 model = glm::translate(glm::mat4(1.0f), { 0.0f, 0.0f, -3.0f });
            model = glm::rotate(model, time * 0.7f, glm::normalize(glm::vec3{ 1.0f, 1.0f, 0.0f }));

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
