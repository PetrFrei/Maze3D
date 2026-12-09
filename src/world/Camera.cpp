#include "world/Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

namespace maze {

    namespace { constexpr glm::vec3 kWorldUp{ 0.0f, 1.0f, 0.0f }; }

    Camera::Camera(const glm::vec3& position, float yawDeg, float pitchDeg)
        : position(position), yawDeg(yawDeg), pitchDeg(pitchDeg) {}

    glm::vec3 Camera::forward() const
    {
        const float yaw = glm::radians(yawDeg);
        const float pitch = glm::radians(pitchDeg);
        return glm::normalize(glm::vec3{
            std::cos(pitch) * std::cos(yaw),
            std::sin(pitch),
            std::cos(pitch) * std::sin(yaw) });
    }

    glm::mat4 Camera::viewMatrix() const
    {
        return glm::lookAt(position, position + forward(), kWorldUp);
    }

    glm::mat4 Camera::projectionMatrix(float aspect) const
    {
        return glm::perspective(glm::radians(fovYDeg), aspect, nearPlane, farPlane);
    }

} // namespace maze