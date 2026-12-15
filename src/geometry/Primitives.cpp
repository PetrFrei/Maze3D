
#include "geometry/Primitives.h"

namespace maze {

    MeshData makeCube(float size)
    {
        struct Face { glm::vec3 n, u, v; };
        static constexpr Face faces[6] = {
            { { 1, 0, 0 },{ 0, 0,-1 },{ 0, 1, 0 } },   // +X
            { { -1, 0, 0 },{ 0, 0, 1 },{ 0, 1, 0 } },   // -X
            { { 0, 1, 0 },{ 1, 0, 0 },{ 0, 0,-1 } },   // +Y
            { { 0,-1, 0 },{ 1, 0, 0 },{ 0, 0, 1 } },   // -Y
            { { 0, 0, 1 },{ 1, 0, 0 },{ 0, 1, 0 } },   // +Z
            { { 0, 0,-1 },{ -1, 0, 0 },{ 0, 1, 0 } },   // -Z
        };
        const float h = size * 0.5f;

        MeshData mesh;
        mesh.vertices.reserve(24);
        mesh.indices.reserve(36);

        for (const Face& f : faces) {
            const auto base = static_cast<uint32_t>(mesh.vertices.size());
            const glm::vec2 corners[4] = { { -1,-1 },{ 1,-1 },{ 1,1 },{ -1,1 } };
            for (const glm::vec2& c : corners) {
                const glm::vec3 pos = (f.n + f.u * c.x + f.v * c.y) * h;
                const glm::vec2 uv = (c + 1.0f) * 0.5f;
                mesh.vertices.push_back({ pos, f.n, uv });
            }
            for (uint32_t i : {0u, 1u, 2u, 2u, 3u, 0u})
                mesh.indices.push_back(base + i);
        }
        return mesh;
    }

    MeshData makeQuad()
    {
        const glm::vec3 facingViewer{ 0.0f, 0.0f, 1.0f };   // unused by the overlay shader
        MeshData mesh;
        mesh.vertices = {
            { { -1.0f, -1.0f, 0.0f }, facingViewer, { 0.0f, 0.0f } },   // bottom left
            { {  1.0f, -1.0f, 0.0f }, facingViewer, { 1.0f, 0.0f } },   // bottom right
            { {  1.0f,  1.0f, 0.0f }, facingViewer, { 1.0f, 1.0f } },   // top right
            { { -1.0f,  1.0f, 0.0f }, facingViewer, { 0.0f, 1.0f } },   // top left
        };
        mesh.indices = { 0, 1, 2, 2, 3, 0 };
        return mesh;
    }

    MeshData makeArrow()
    {
        const glm::vec3 up{ 0.0f, 0.0f, 1.0f };
        MeshData mesh;
        mesh.vertices = {
            { {  0.5f,  0.0f,  0.0f }, up, { 1.0f, 0.5f } },   // tip
            { { -0.5f,  0.35f, 0.0f }, up, { 0.0f, 1.0f } },
            { { -0.5f, -0.35f, 0.0f }, up, { 0.0f, 0.0f } },
        };
        mesh.indices = { 0, 1, 2 };   // counter-clockwise seen from +Z
        return mesh;
    }

} // namespace