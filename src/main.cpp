#include "app/Window.h"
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

        // Interleaved data: each vertex = position (x, y, z) followed by colour (r, g, b).
        const float vertices[] = {
            -0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   // bottom left, red
             0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   // bottom right, green
             0.0f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   // top, blue
        };

        GLuint vao = 0;
        GLuint vbo = 0;
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);                       // from here on, the VAO records the layout

        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);   // copy to the GPU

        const GLsizei stride = 6 * sizeof(float);     // bytes from one vertex to the next
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(0));
        glEnableVertexAttribArray(0);                 // slot 0 = aPosition
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(3 * sizeof(float)));
        glEnableVertexAttribArray(1);                 // slot 1 = aColor

        glClearColor(0.02f, 0.02f, 0.03f, 1.0f); // GL is a state machine: set once, it stays
        while (!window.shouldClose()) {
            if (window.isKeyDown(GLFW_KEY_ESCAPE)) {
                window.requestClose();
            }

            glClear(GL_COLOR_BUFFER_BIT); // draw into the back buffer
            shader.use();
            glBindVertexArray(vao);
            glDrawArrays(GL_TRIANGLES, 0, 3);         // 3 vertices from the start → 1 triangle
            window.swapBuffers();         // show it
            window.pollEvents();          // process OS events (input, close button)
        }

        glDeleteBuffers(1, &vbo);           // temporary manual cleanup;
        glDeleteVertexArrays(1, &vao);
    }
    catch (const std::exception& e) {
        std::fprintf(stderr, "Fatal error: %s\n", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
