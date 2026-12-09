#pragma once

#include <memory>
#include <string>

struct GLFWwindow;

namespace maze {

/// Owns the GLFW library, one window and its OpenGL context.
/// Everything is created in the constructor and released automatically (RAII).
class Window
{
public:
    Window(int width, int height, const std::string& title);

    // A window is a unique OS resource: copying it makes no sense, and moving
    // isn't needed. Deleting these turns misuse into a compile error.
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    [[nodiscard]] bool shouldClose() const;
    void requestClose();
    [[nodiscard]] bool isKeyDown(int key) const;

    void swapBuffers();
    void pollEvents();

    [[nodiscard]] GLFWwindow* handle() const { return m_window.get(); }

    struct FramebufferSize { int width; int height; };
    
    [[nodiscard]] FramebufferSize framebufferSize() const;

private:
    /// glfwInit() in the constructor, glfwTerminate() in the destructor.
    struct GlfwLibrary
    {
        GlfwLibrary();
        ~GlfwLibrary();
        GlfwLibrary(const GlfwLibrary&) = delete;
        GlfwLibrary& operator=(const GlfwLibrary&) = delete;
    };

    /// Lets std::unique_ptr call glfwDestroyWindow() instead of delete.
    struct WindowDeleter
    {
        void operator()(GLFWwindow* window) const noexcept;
    };

    // ORDER MATTERS: members are constructed top to bottom and destroyed bottom
    // to top. GLFW must be initialised before the window exists, and the window
    // must be destroyed before GLFW is terminated.
    GlfwLibrary m_glfw;
    std::unique_ptr<GLFWwindow, WindowDeleter> m_window;
};

} // namespace maze
