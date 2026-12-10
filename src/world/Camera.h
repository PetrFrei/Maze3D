#pragma once
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace maze {

    class Camera
    {
    public:
        //Keep it inside 90 degrees to prevent swapping left and right
        static constexpr float kMaxPitchDeg = 89.0f;

        explicit Camera(const glm::vec3& position = { 0.0f, 0.0f, 0.0f },
            float yawDeg = -90.0f, float pitchDeg = 0.0f);

        /// Adds to yaw/pitch. Pitch is clamped to ±kMaxPitchDeg, and yaw is wrapped.
        void rotate(float deltaYawDeg, float deltaPitchDeg);

        [[nodiscard]] glm::mat4 viewMatrix() const;
        [[nodiscard]] glm::mat4 projectionMatrix(float aspect) const;
        [[nodiscard]] glm::vec3 forward() const;
        /// Forward projected onto the ground (y = 0), unit length. Used for walking.
        [[nodiscard]] glm::vec3 flatForward() const;
        /// Right of flatForward on the ground, unit length. Used for strafing.
        [[nodiscard]] glm::vec3 flatRight() const;

        glm::vec3 position;

        //TODO make private so that no one can change yaw and pitch degrees
        float yawDeg;
        float pitchDeg;
        float fovYDeg = 70.0f;
        float nearPlane = 0.05f;
        float farPlane = 100.0f;
    };

} // namespace maze