#pragma once

#include <string>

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
        [[nodiscard]] unsigned int id() const { return m_program; }

    private:
        unsigned int m_program = 0;   // 0 = "no program"; GL never hands out 0
    };

} // namespace maze