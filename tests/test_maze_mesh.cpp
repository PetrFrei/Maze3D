#include "core/Maze.h"
#include "geometry/MazeMeshBuilder.h"
#include <algorithm>

#include <doctest/doctest.h>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace maze;

namespace {
    constexpr std::size_t kVertsPerFace = 4;
    constexpr std::size_t kIndicesPerFace = 6;

    std::size_t faceCount(const MeshData& m) { return m.vertices.size() / kVertsPerFace; }

    GridPos cellAt(const glm::vec3& p)
    {
        return { static_cast<int>(std::floor(p.x)), static_cast<int>(std::floor(p.z)) };
    }

    /// Every triangle must be counter-clockwise seen from the side its normal points to,
    /// otherwise back-face culling would remove it.
    void checkWinding(const MeshData& mesh)
    {
        REQUIRE(!mesh.indices.empty());
        REQUIRE(mesh.indices.size() % 3 == 0);
        for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
            const Vertex& a = mesh.vertices.at(mesh.indices[i]);
            const Vertex& b = mesh.vertices.at(mesh.indices[i + 1]);
            const Vertex& c = mesh.vertices.at(mesh.indices[i + 2]);
            const glm::vec3 facing = glm::cross(b.position - a.position, c.position - a.position);
            CHECK(glm::dot(facing, a.normal) > 0.0f);
        }
    }

    /// One quad over a 5 x 3 grid, at height y, with the given vertical normal.
    void checkHorizontalQuad(const MeshData& mesh, float y, float normalY)
    {
        REQUIRE(faceCount(mesh) == 1);
        CHECK(mesh.indices.size() == kIndicesPerFace);

        glm::vec3 low = mesh.vertices[0].position;
        glm::vec3 high = low;
        for (const Vertex& v : mesh.vertices) {
            low = glm::min(low, v.position);
            high = glm::max(high, v.position);
            CHECK(v.normal.y == doctest::Approx(normalY));
        }
        CHECK(low == glm::vec3{ 0.0f, y, 0.0f });
        CHECK(high == glm::vec3{ 5.0f, y, 3.0f });
    }
}

TEST_CASE("a lone pillar has exactly 4 faces")
{
    const Maze maze = parseMaze({ "...",
                                  ".#.",
                                  "..." });
    const MeshData mesh = buildWallMesh(maze);
    CHECK(faceCount(mesh) == 4);
    CHECK(mesh.indices.size() == 4 * kIndicesPerFace);
}

TEST_CASE("two touching walls hide the shared faces: 6, not 8")
{
    const Maze maze = parseMaze({ "....",
                                  ".##.",
                                  "...." });
    CHECK(faceCount(buildWallMesh(maze)) == 6);
}

TEST_CASE("solid or empty mazes produce no faces (boundary is never drawn)")
{
    CHECK(buildWallMesh(parseMaze({ "###", "###" })).vertices.empty());
    CHECK(buildWallMesh(parseMaze({ "...", "..." })).vertices.empty());
}

TEST_CASE("every face sits between a wall and a floor, normal pointing into the floor")
{
    const Maze maze = parseMaze({ "#####",
                                  "#...#",
                                  "#.#.#",
                                  "#...#",
                                  "#####" });
    const MeshData mesh = buildWallMesh(maze);
    REQUIRE(!mesh.vertices.empty());

    for (std::size_t f = 0; f < mesh.vertices.size(); f += kVertsPerFace) {
        glm::vec3 centre{ 0.0f };
        for (std::size_t i = 0; i < kVertsPerFace; ++i) centre += mesh.vertices[f + i].position;
        centre /= static_cast<float>(kVertsPerFace);

        const glm::vec3 n = mesh.vertices[f].normal;
        CHECK_FALSE(maze.isWall(cellAt(centre + n * 0.25f)));  // in front: corridor
        CHECK(maze.isWall(cellAt(centre - n * 0.25f)));        // behind: the wall itself
    }
}

TEST_CASE("indices are in range and walls have the requested height")
{
    const Maze maze = parseMaze({ "...", ".#.", "..." });
    const MeshData mesh = buildWallMesh(maze, 2.5f);

    for (uint32_t i : mesh.indices) CHECK(i < mesh.vertices.size());

    float maxY = 0.0f;
    for (const Vertex& v : mesh.vertices) maxY = std::max(maxY, v.position.y);
    CHECK(maxY == doctest::Approx(2.5f));
}

TEST_CASE("floor covers the whole grid at y = 0 and faces up")
{
    checkHorizontalQuad(buildFloorMesh(Maze(5, 3)), 0.0f, 1.0f);   // non-square: catches swapped axes
}

TEST_CASE("ceiling covers the whole grid at wall height and faces down")
{
    checkHorizontalQuad(buildCeilingMesh(Maze(5, 3), 2.5f), 2.5f, -1.0f);
}

TEST_CASE("every triangle is counter-clockwise seen from its normal side")
{
    const Maze maze = parseMaze({ "...", ".#.", "..." });   // a pillar has all 4 wall directions
    checkWinding(buildWallMesh(maze));
    checkWinding(buildFloorMesh(maze));
    checkWinding(buildCeilingMesh(maze));
}

TEST_CASE("UVs are in world units, so a texture repeats once per cell")
{
    const MeshData walls = buildWallMesh(parseMaze({ "...", ".#.", "..." }), 2.5f);
    REQUIRE(!walls.vertices.empty());
    for (const Vertex& v : walls.vertices) {
        CHECK(v.uv.y == doctest::Approx(v.position.y));   // v grows upwards: images are not upside down
        CHECK((v.uv.x == 0.0f || v.uv.x == 1.0f));        // one wall face is one cell wide
    }

    for (const MeshData& mesh : { buildFloorMesh(Maze(5, 3)), buildCeilingMesh(Maze(5, 3)) }) {
        glm::vec2 high{ 0.0f };
        for (const Vertex& v : mesh.vertices) high = glm::max(high, v.uv);
        CHECK(high == glm::vec2{ 5.0f, 3.0f });
    }
}

TEST_CASE("the exit marker covers the exit square, just above the floor, facing up")
{
    const GridPos exit{ 3, 1 };   // x != y: catches swapped axes
    const MeshData mesh = buildExitMarkerMesh(exit);
    REQUIRE(faceCount(mesh) == 1);
    checkWinding(mesh);

    glm::vec3 low = mesh.vertices[0].position;
    glm::vec3 high = low;
    for (const Vertex& v : mesh.vertices) {
        low = glm::min(low, v.position);
        high = glm::max(high, v.position);
        CHECK(v.normal.y == doctest::Approx(1.0f));
    }
    CHECK(low.x == 3.0f);
    CHECK(high.x == 4.0f);
    CHECK(low.z == 1.0f);
    CHECK(high.z == 2.0f);
    CHECK(low.y > 0.0f);           // above the floor: no z-fighting
    CHECK(low.y == high.y);        // flat
    CHECK(low.y < 0.05f);          // and too low to trip over
}

TEST_CASE("the minimap covers exactly the wall squares, one quad per run in a row")
{
    const Maze maze = parseMaze({ "#####",     // one run
                                  "#.#.#",     // three runs
                                  "##..#" });  // two runs (5 x 3: catches swapped axes)
    const MeshData mesh = buildMinimapWallMesh(maze);
    CHECK(faceCount(mesh) == 6);

    // Each quad's bounding box; all of them lie flat at z = 0.
    std::vector<std::pair<glm::vec3, glm::vec3>> boxes;
    for (std::size_t f = 0; f < mesh.vertices.size(); f += kVertsPerFace) {
        glm::vec3 low = mesh.vertices[f].position;
        glm::vec3 high = low;
        for (std::size_t i = 0; i < kVertsPerFace; ++i) {
            low = glm::min(low, mesh.vertices[f + i].position);
            high = glm::max(high, mesh.vertices[f + i].position);
        }
        CHECK(low.z == 0.0f);
        CHECK(high.z == 0.0f);
        boxes.emplace_back(low, high);
    }

    // The centre of a square is inside some quad exactly when the square is a wall.
    for (int y = 0; y < maze.height(); ++y) {
        for (int x = 0; x < maze.width(); ++x) {
            const float cx = static_cast<float>(x) + 0.5f;
            const float cy = static_cast<float>(y) + 0.5f;
            const bool covered = std::any_of(boxes.begin(), boxes.end(), [&](const auto& box) {
                return cx > box.first.x && cx < box.second.x && cy > box.first.y && cy < box.second.y;
            });
            CHECK(covered == maze.isWall({ x, y }));
        }
    }
}

TEST_CASE("parseMaze rejects ragged rows")
{
    CHECK_THROWS_AS(parseMaze({ "###", "##" }), std::invalid_argument);
}