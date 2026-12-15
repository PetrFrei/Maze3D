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

        // A hundredth of a square: invisible, but far more than the depth buffer can resolve
        // at any distance where the marker is still in view.
        constexpr float kMarkerLift = 0.01f;

        /// Appends one rectangle that starts at `corner` and spans the two edges.
        /// It is visible from the side that cross(edgeU, edgeV) points to: the corners
        /// corner → +U → +U+V → +V are counter-clockwise seen from there. The normal comes
        /// from the same cross product, so winding and normal can never disagree.
        void appendQuad(MeshData& mesh, const glm::vec3& corner,
                        const glm::vec3& edgeU, const glm::vec3& edgeV)
        {
            const glm::vec3 normal = glm::normalize(glm::cross(edgeU, edgeV));

            // UVs are measured in world units, so a texture repeats once per cell (step 18).
            const float uLength = glm::length(edgeU);
            const float vLength = glm::length(edgeV);

            const auto first = static_cast<uint32_t>(mesh.vertices.size());
            mesh.vertices.push_back({ corner,                 normal, { 0.0f,    0.0f } });
            mesh.vertices.push_back({ corner + edgeU,         normal, { uLength, 0.0f } });
            mesh.vertices.push_back({ corner + edgeU + edgeV, normal, { uLength, vLength } });
            mesh.vertices.push_back({ corner + edgeV,         normal, { 0.0f,    vLength } });

            for (uint32_t i : { 0u, 1u, 2u, 2u, 3u, 0u }) {
                mesh.indices.push_back(first + i);
            }
        }

        /// Appends the side of wall cell (x, y) that faces `normal`.
        void appendWallFace(MeshData& mesh, int x, int y, const glm::vec3& normal, float height)
        {
            // Looking at the face from the corridor, u points right and kUp points up.
            const glm::vec3 u = glm::cross(kUp, normal);   // so that cross(u, kUp) == normal

            // Bottom centre of the face: cell centre pushed half a cell towards the neighbour.
            const glm::vec3 cellCentre{ static_cast<float>(x) + 0.5f, 0.0f,
                                        static_cast<float>(y) + 0.5f };
            const glm::vec3 base = cellCentre + normal * 0.5f;

            appendQuad(mesh, base - u * 0.5f, u, kUp * height);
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

    MeshData buildFloorMesh(const Maze& maze)
    {
        const float width = static_cast<float>(maze.width());    // along world X
        const float depth = static_cast<float>(maze.height());   // grid height = world Z

        // X × (-Z) = +Y: faces up. Starts at the far-Z corner because edgeV runs towards -Z.
        MeshData mesh;
        appendQuad(mesh, { 0.0f, 0.0f, depth }, { width, 0.0f, 0.0f }, { 0.0f, 0.0f, -depth });
        return mesh;
    }

    MeshData buildCeilingMesh(const Maze& maze, float height)
    {
        const float width = static_cast<float>(maze.width());
        const float depth = static_cast<float>(maze.height());

        // X × (+Z) = -Y: faces down. Reversing edgeV is what flips the winding.
        MeshData mesh;
        appendQuad(mesh, { 0.0f, height, 0.0f }, { width, 0.0f, 0.0f }, { 0.0f, 0.0f, depth });
        return mesh;
    }

    MeshData buildExitMarkerMesh(GridPos exit)
    {
        // Same corner and edge directions as the floor, one square in size. The floor's UV at
        // this corner differs from ours (0, 0) only by whole numbers, and GL_REPEAT can't tell
        // whole numbers apart, so the two textures line up exactly.
        const glm::vec3 corner{ static_cast<float>(exit.x), kMarkerLift, static_cast<float>(exit.y) + 1.0f };

        MeshData mesh;
        appendQuad(mesh, corner, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f });
        return mesh;
    }

    MeshData buildMinimapWallMesh(const Maze& maze)
    {
        MeshData mesh;
        for (int y = 0; y < maze.height(); ++y) {
            int x = 0;
            while (x < maze.width()) {
                if (!maze.isWall({ x, y })) {
                    ++x;
                    continue;
                }
                const int runStart = x;
                while (x < maze.width() && maze.isWall({ x, y })) {
                    ++x;                                  // x stops on the first floor square, or the edge
                }
                const float runLength = static_cast<float>(x - runStart);
                appendQuad(mesh, { static_cast<float>(runStart), static_cast<float>(y), 0.0f },
                           { runLength, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f });
            }
        }
        return mesh;
    }

} // namespace maze