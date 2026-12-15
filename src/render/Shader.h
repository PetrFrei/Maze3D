#pragma once

#include <string>
#include <glm/fwd.hpp>       // forward-declares glm::mat4 and glm::vec3, cheap to include

namespace maze {

    /// A linked GLSL program (vertex + fragment). Owns the GL program object (RAII).
    /// Throws std::runtime_error with the driver's info log if compiling or linking fails.
    class Shader
    {
    public:
        Shader(const std::string& vertexPath, const std::string& fragmentPath);
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;
        Shader(Shader&& other) noexcept;
        Shader& operator=(Shader&& other) noexcept;

        void use() const;
        /// Call the setters after use()
        void setMat4(const char* name, const glm::mat4& m) const;
        void setVec3(const char* name, const glm::vec3& v) const;
        void setFloat(const char* name, float value) const;
        void setInt(const char* name, int value) const;   // also for samplers: the texture unit
        [[nodiscard]] unsigned int id() const { return m_program; }

    private:
        unsigned int m_program = 0;   // 0 = "no program"; GL never hands out 0
    };

} // namespace maze