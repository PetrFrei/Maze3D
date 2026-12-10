#pragma once

#include <glm/vec2.hpp>

struct GLFWwindow;

namespace maze {

    /// Per-frame input state. Call update() once per frame, after pollEvents().
    class Input
    {
    public:
        explicit Input(GLFWwindow* window);

        void update();

        [[nodiscard]] bool isKeyDown(int key) const;
        [[nodiscard]] glm::vec2 mouseDelta() const { return m_mouseDelta; }

    private:
        GLFWwindow* m_window;        // non-owning: Window owns it and must outlive Input
        glm::dvec2 m_lastCursorPosition{ 0.0 };
        glm::vec2  m_mouseDelta{ 0.0f };
        bool       m_firstUpdate = true;
    };

} // namespace