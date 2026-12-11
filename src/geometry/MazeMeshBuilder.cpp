#include "geometry/MazeMeshBuilder.h"

#include <glm/geometric.hpp>

namespace maze {

    namespace {
        struct Side {
            GridPos   offset;  // which neighbour this side faces
            glm::vec3 normal;  // outward normal in world space (grid y → world z)
        };

        constexpr Side kSides[4] = {
            { { 1,  0 },{ 1.0f, 0.0f,  0.0f } },  // +X (east)
            { { -1,  0 },{ -1.0f, 0.0f,  0.0f } },  // -X (west)
            { { 0,  1 },{ 0.0f, 0.0f,  1.0f } },  // +Z (south)
            { { 0, -1 },{ 0.0f, 0.0f, -1.0f } },  // -Z (north)
        };

        constexpr glm::vec3 kUp{ 0.0f, 1.0f, 0.0f };

        /// Appends one vertical quad covering the side of cell (x, y) that faces `normal`.
        void appendWallFace(MeshData& mesh, int x, int y, const glm::vec3& normal, float height)
        {
            // In-face axes, the same trick as makeCube: u × v = n means the corners
            // BL→BR→TR→TL are counter-clockwise seen from the front (from the corridor).
            const glm::vec3 v = kUp;
            const glm::vec3 u = glm::cross(v, normal);   // so that cross(u, v) == normal

            // Bottom centre of the face: cell centre pushed half a cell towards the neighbour.
            const glm::vec3 cellCentre{ static_cast<float>(x) + 0.5f, 0.0f,
                                        static_cast<float>(y) + 0.5f };
            const glm::vec3 base = cellCentre + normal * 0.5f;

            const glm::vec3 bl = base - u * 0.5f;
            const glm::vec3 br = base + u * 0.5f;
            const glm::vec3 tr = br + v * height;
            const glm::vec3 tl = bl + v * height;

            const auto first = static_cast<uint32_t>(mesh.vertices.size());
            // UV v goes up to `height` (not 1) so a texture keeps its proportions on taller walls (step 18).
            mesh.vertices.push_back({ bl, normal,{ 0.0f, 0.0f } });
            mesh.vertices.push_back({ br, normal,{ 1.0f, 0.0f } });
            mesh.vertices.push_back({ tr, normal,{ 1.0f, height } });
            mesh.vertices.push_back({ tl, normal,{ 0.0f, height } });

            for (uint32_t i : { 0u, 1u, 2u, 2u, 3u, 0u }) {
                mesh.indices.push_back(first + i);
            }
        }
    } // namespace

    MeshData buildWallMesh(const Maze& maze, float wallHeight)
    {
        MeshData mesh;
        for (int y = 0; y < maze.height(); ++y) {
            for (int x = 0; x < maze.width(); ++x) {
                if (!maze.isWall({ x, y })) {
                    continue;                             // floor cells make no walls
                }
                for (const Side& side : kSides) {
                    const GridPos neighbour{ x + side.offset.x, y + side.offset.y };
                    if (maze.isWall(neighbour)) {
                        continue;                         // hidden face: wall against wall, or the boundary
                    }
                    appendWallFace(mesh, x, y, side.normal, wallHeight);
                }
            }
        }
        return mesh;
    }

} // namespace maze