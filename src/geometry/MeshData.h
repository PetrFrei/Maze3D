#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include <cstdint>
#include <vector>

namespace maze {

    struct Vertex
    {
        glm::vec3 position;   // 12 bytes, offset 0
        glm::vec3 normal;     // 12 bytes, offset 12
        glm::vec2 uv;         //  8 bytes, offset 24
    };                        // 32 bytes total

    // GPU reads as raw bytes so it needs to be exactly the size we tell it
    static_assert(sizeof(Vertex) == 8 * sizeof(float), "Vertex must be tightly packed");

    struct MeshData
    {
        std::vector<Vertex>   vertices;
        std::vector<uint32_t> indices;
    };

} // namespace maze