#include "app/Window.h"
#include "geometry/MeshData.h"
#include "render/Mesh.h"
#include "render/Shader.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstdlib>
#include <exception>

int main()
{
    try {
        maze::Window window(1280, 720, "Maze3D");

        maze::Shader shader(std::string(MAZE_ASSET_DIR) + "/shaders/basic.vert",
            std::string(MAZE_ASSET_DIR) + "/shaders/basic.frag");

        maze::MeshData quadData;
        const glm::vec3 n{ 0.0f, 0.0f, 1.0f };               // facing the viewer (+Z)
        quadData.vertices = {
            { { -0.5f, -0.5f, 0.0f }, n,{ 0.0f, 0.0f } },       // 0 bottom left
            { { 0.5f, -0.5f, 0.0f }, n,{ 1.0f, 0.0f } },       // 1 bottom right
            { { 0.5f,  0.5f, 0.0f }, n,{ 1.0f, 1.0f } },       // 2 top right
            { { -0.5f,  0.5f, 0.0f }, n,{ 0.0f, 1.0f } },       // 3 top left
        };
        quadData.indices = { 0, 1, 2,   2, 3, 0 };         // two counter-clockwise triangles

        maze::Mesh quad(quadData);

        glClearColor(0.02f, 0.02f, 0.03f, 1.0f); // GL is a state machine: set once, it stays
        while (!window.shouldClose()) {
            if (window.isKeyDown(GLFW_KEY_ESCAPE)) {
                window.requestClose();
            }

            glClear(GL_COLOR_BUFFER_BIT); // draw into the back buffer
            shader.use();
            quad.draw();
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
