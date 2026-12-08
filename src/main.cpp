#include <cstdio>
#include <cstdlib>

#include <GL/glew.h>
#include <GLFW/glfw3.h> 

namespace {
    // GLFW error reporting
    void onGlfwError(int errorCode, const char* description)
    {
        std::fprintf(stderr, "GLFW error %d: %s\n", errorCode, description);
    }

    // Listening for key changes
    void onKey(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) 
    {
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
    }
} // namespace

int main()
{
    // Initialise GLFW
    glfwSetErrorCallback(onGlfwError);
    if (!glfwInit()) {
        return EXIT_FAILURE;
    }

    // Ask for OpenGL 3.3 core-profile context
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // no deprecated fixed-function API
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);          // required on macOS

    // Create the window
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Maze3D", nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        return EXIT_FAILURE;
    }
    glfwMakeContextCurrent(window);  // GL calls on this thread now go to this context
    glfwSwapInterval(1);             // vsync

    // Load the OpenGL function pointers. This needs a current context.
    glewExperimental = GL_TRUE;      // needed for core profiles with GLEW
    if (glewInit() != GLEW_OK) {
        std::fprintf(stderr, "Failed to initialise GLEW\n");
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }
    std::printf("OpenGL %s on %s\n",
        reinterpret_cast<const char*>(glGetString(GL_VERSION)),
        reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

    glfwSetKeyCallback(window, onKey);

    // Main loop
    glClearColor(0.02f, 0.02f, 0.03f, 1.0f);  // GL is a state machine: set once, it stays
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);   // draw into the back buffer
        glfwSwapBuffers(window);        // show it (swap back and front buffers)
        glfwPollEvents();               // process OS events
    }

    // Clean up
    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
