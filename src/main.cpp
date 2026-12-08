#include "app/Window.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstdlib>
#include <exception>

int main()
{
    try {
        maze::Window window(1280, 720, "Maze3D");

        glClearColor(0.02f, 0.02f, 0.03f, 1.0f); // GL is a state machine: set once, it stays
        while (!window.shouldClose()) {
            if (window.isKeyDown(GLFW_KEY_ESCAPE)) {
                window.requestClose();
            }

            glClear(GL_COLOR_BUFFER_BIT); // draw into the back buffer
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
