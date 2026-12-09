#include "app/Window.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <cstdio>
#include <stdexcept>

namespace maze {

namespace {

void onGlfwError(int errorCode, const char* description)
{
    std::fprintf(stderr, "GLFW error %d: %s\n", errorCode, description);
}

} // namespace

// --- GlfwLibrary -----------------------------------------------------------------

Window::GlfwLibrary::GlfwLibrary()
{
    glfwSetErrorCallback(onGlfwError);
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialise GLFW");
    }
}

Window::GlfwLibrary::~GlfwLibrary()
{
    glfwTerminate();
}

// --- WindowDeleter ---------------------------------------------------------------

void Window::WindowDeleter::operator()(GLFWwindow* window) const noexcept
{
    glfwDestroyWindow(window);
}

// --- Window ----------------------------------------------------------------------

Window::Window(int width, int height, const std::string& title)
{
    // m_glfw is already constructed here, so GLFW is initialised.

    // Ask for an OpenGL 3.3 core-profile context.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE); // required on macOS

    m_window.reset(glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr));
    if (!m_window) {
        throw std::runtime_error("Failed to create a window with an OpenGL 3.3 context");
    }
    glfwMakeContextCurrent(m_window.get());
    glfwSwapInterval(1); // vsync

    // Load the OpenGL function pointers. This needs a current context.
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        throw std::runtime_error("Failed to initialise GLEW");
    }

    std::printf("OpenGL %s on %s\n",
        reinterpret_cast<const char*>(glGetString(GL_VERSION)),
        reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(m_window.get()) != 0;
}

void Window::requestClose()
{
    glfwSetWindowShouldClose(m_window.get(), GLFW_TRUE);
}

bool Window::isKeyDown(int key) const
{
    return glfwGetKey(m_window.get(), key) == GLFW_PRESS;
}

void Window::swapBuffers()
{
    glfwSwapBuffers(m_window.get());
}

void Window::pollEvents()
{
    glfwPollEvents();
}

Window::FramebufferSize Window::framebufferSize() const
{
    FramebufferSize s{};
    glfwGetFramebufferSize(m_window.get(), &s.width, &s.height);
    return s;
}

} // namespace maze
