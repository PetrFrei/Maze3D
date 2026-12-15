#include "render/Shader.h"

#include <GL/glew.h>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>   // std::exchange

namespace maze {

    namespace {
        // Could be moved to separate file, but this is everything we will ever read
        // so leave it here for now
        std::string readFile(const std::string& path)
        {
            std::ifstream file(path);
            if (!file) {
                throw std::runtime_error("Cannot open shader file: " + path);
            }
            std::stringstream buffer;
            buffer << file.rdbuf();          // read the whole file in one go
            return buffer.str();
        }

        /// Deletes a shader stage when it goes out of scope, so nothing leaks when we throw.
        struct StageGuard
        {
            GLuint id;
            ~StageGuard() { glDeleteShader(id); }
        };

        GLuint compileStage(GLenum type, const std::string& source, const std::string& path)
        {
            GLuint stage = glCreateShader(type);
            const char* text = source.c_str();
            glShaderSource(stage, 1, &text, nullptr);   // 1 string, null-terminated
            glCompileShader(stage);

            GLint ok = GL_FALSE;
            glGetShaderiv(stage, GL_COMPILE_STATUS, &ok);
            if (ok != GL_TRUE) {
                GLint length = 0;
                glGetShaderiv(stage, GL_INFO_LOG_LENGTH, &length);
                std::string log(static_cast<std::size_t>(length), '\0');
                glGetShaderInfoLog(stage, length, nullptr, log.data());
                glDeleteShader(stage);
                throw std::runtime_error("Failed to compile " + path + ":\n" + log);
            }
            return stage;
        }
    } // namespace

    Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
    {
        StageGuard vertex{ compileStage(GL_VERTEX_SHADER, readFile(vertexPath), vertexPath) };
        StageGuard fragment{ compileStage(GL_FRAGMENT_SHADER, readFile(fragmentPath), fragmentPath) };

        GLuint program = glCreateProgram();
        glAttachShader(program, vertex.id);
        glAttachShader(program, fragment.id);
        glLinkProgram(program);

        GLint ok = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &ok);
        if (ok != GL_TRUE) {
            GLint length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
            std::string log(static_cast<std::size_t>(length), '\0');
            glGetProgramInfoLog(program, length, nullptr, log.data());
            glDeleteProgram(program);
            throw std::runtime_error("Failed to link " + vertexPath + " + " + fragmentPath + ":\n" + log);
        }

        glDetachShader(program, vertex.id);
        glDetachShader(program, fragment.id);
        m_program = program;   // only now does the object own it
    }

    Shader::~Shader()
    {
        glDeleteProgram(m_program);   // 0 is ignored, so moved-from objects are fine
    }

    Shader::Shader(Shader&& other) noexcept
        : m_program(std::exchange(other.m_program, 0))
    {}

    Shader& Shader::operator=(Shader&& other) noexcept
    {
        if (this != &other) {
            glDeleteProgram(m_program);                     // drop what we held
            m_program = std::exchange(other.m_program, 0);  // take theirs
        }
        return *this;
    }

    void Shader::use() const
    {
        glUseProgram(m_program);
    }

    void Shader::setMat4(const char* name, const glm::mat4& m) const
    {
        //TODO cache later
        const GLint loc = glGetUniformLocation(m_program, name);
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(m));
    }

    void Shader::setVec3(const char* name, const glm::vec3& v) const
    {
        const GLint loc = glGetUniformLocation(m_program, name);
        glUniform3fv(loc, 1, glm::value_ptr(v));
    }

    void Shader::setFloat(const char* name, float value) const
    {
        glUniform1f(glGetUniformLocation(m_program, name), value);
    }

    void Shader::setInt(const char* name, int value) const
    {
        const GLint loc = glGetUniformLocation(m_program, name);
        glUniform1i(loc, value);
    }

} // namespace maze