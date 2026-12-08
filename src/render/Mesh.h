#pragma once

namespace maze {

    struct MeshData;

    /// Geometry uploaded to the GPU (VAO + VBO + EBO). RAII, move-only.
    class Mesh
    {
    public:
        explicit Mesh(const MeshData& data);
        ~Mesh();

        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;
        Mesh(Mesh&& other) noexcept;
        Mesh& operator=(Mesh&& other) noexcept;

        void draw() const;

    private:
        void release() noexcept;

        unsigned int m_vao = 0;
        unsigned int m_vbo = 0;
        unsigned int m_ebo = 0;
        int          m_indexCount = 0;
    };

} // namespace maze