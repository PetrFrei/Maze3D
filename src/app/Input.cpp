#include "app/Input.h"
#include <GLFW/glfw3.h>

namespace maze {

    Input::Input(GLFWwindow* window)
        : m_window(window)
    {
        // Hide the cursor and lock it to the window. GLFW then reports an
        // unbounded "virtual" position, so you can keep turning forever without
        // hitting the edge of the screen.
        glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        // Raw motion skips the OS's pointer acceleration: 1 mm of mouse always
        // gives the same angle.
        if (glfwRawMouseMotionSupported()) {
            glfwSetInputMode(m_window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
        }
    }

    void Input::update()
    {
        glm::dvec2 currentCursorPosition;
        glfwGetCursorPos(m_window, &currentCursorPosition.x, &currentCursorPosition.y);

        // There is no "previous" position on the first frame. Using {0,0} would
        // make the camera jump hundreds of pixels worth of rotation on startup.
        if (m_firstUpdate) {
            m_lastCursorPosition = currentCursorPosition;
            m_firstUpdate = false;
        }

        m_mouseDelta = glm::vec2(currentCursorPosition - m_lastCursorPosition);
        m_lastCursorPosition = currentCursorPosition;
    }

    bool Input::isKeyDown(int key) const
    {
        return glfwGetKey(m_window, key) == GLFW_PRESS;
    }

} // namespace maze