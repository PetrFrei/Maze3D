#pragma once
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace maze {

    class Camera
    {
    public:
        explicit Camera(const glm::vec3& position = { 0.0f, 0.0f, 0.0f },
            float yawDeg = -90.0f, float pitchDeg = 0.0f);

        [[nodiscard]] glm::mat4 viewMatrix() const;
        [[nodiscard]] glm::mat4 projectionMatrix(float aspect) const;
        [[nodiscard]] glm::vec3 forward() const;

        glm::vec3 position;
        float yawDeg;
        float pitchDeg;
        float fovYDeg = 70.0f;
        float nearPlane = 0.05f;
        float farPlane = 100.0f;
    };

} // namespace maze