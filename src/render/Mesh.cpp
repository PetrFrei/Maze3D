#include "render/Mesh.h"
#include "geometry/MeshData.h"

#include <GL/glew.h>

#include <cstddef>    // offsetof
#include <utility>    // std::exchange

namespace maze {

    Mesh::Mesh(const MeshData& data)
        : m_indexCount(static_cast<int>(data.indices.size()))
    {
        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
        glGenBuffers(1, &m_ebo);

        glBindVertexArray(m_vao);   // bind the vao first

        // vertex bytes to VBO
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(data.vertices.size() * sizeof(Vertex)),
            data.vertices.data(), GL_STATIC_DRAW);

        // index bytes to EBO.
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(data.indices.size() * sizeof(uint32_t)),
            data.indices.data(), GL_STATIC_DRAW);

        // describe one Vertex to the GPU: (slot, count, type, normalise, stride, offset)
        constexpr GLsizei stride = sizeof(Vertex);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride,
            reinterpret_cast<void*>(offsetof(Vertex, position)));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
            reinterpret_cast<void*>(offsetof(Vertex, normal)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride,
            reinterpret_cast<void*>(offsetof(Vertex, uv)));
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);   // stop recording, so later binds can't change this VAO by accident
    }

    Mesh::~Mesh() { release(); }

    Mesh::Mesh(Mesh&& other) noexcept
        : m_vao(std::exchange(other.m_vao, 0)),
        m_vbo(std::exchange(other.m_vbo, 0)),
        m_ebo(std::exchange(other.m_ebo, 0)),
        m_indexCount(std::exchange(other.m_indexCount, 0))
    {}

    Mesh& Mesh::operator=(Mesh&& other) noexcept
    {
        if (this != &other) {
            release();   // free what we currently own first
            m_vao = std::exchange(other.m_vao, 0);
            m_vbo = std::exchange(other.m_vbo, 0);
            m_ebo = std::exchange(other.m_ebo, 0);
            m_indexCount = std::exchange(other.m_indexCount, 0);
        }
        return *this;
    }

    void Mesh::release() noexcept
    {
        // Deleting handle 0 is a no-op in GL, so a moved-from Mesh is safe to destroy.
        glDeleteVertexArrays(1, &m_vao);
        glDeleteBuffers(1, &m_vbo);
        glDeleteBuffers(1, &m_ebo);
        m_vao = m_vbo = m_ebo = 0;
        m_indexCount = 0;
    }

    void Mesh::draw() const
    {
        if (m_indexCount == 0) return;   // e.g. a maze with no visible walls
        glBindVertexArray(m_vao);
        glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    }

} // namespace maze