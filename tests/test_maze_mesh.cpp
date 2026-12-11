#include "core/Maze.h"
#include "geometry/MazeMeshBuilder.h"
#include <algorithm>

#include <doctest/doctest.h>
#include <cmath>
#include <stdexcept>

using namespace maze;

namespace {
    constexpr std::size_t kVertsPerFace = 4;
    constexpr std::size_t kIndicesPerFace = 6;

    std::size_t faceCount(const MeshData& m) { return m.vertices.size() / kVertsPerFace; }

    GridPos cellAt(const glm::vec3& p)
    {
        return { static_cast<int>(std::floor(p.x)), static_cast<int>(std::floor(p.z)) };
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

TEST_CASE("parseMaze rejects ragged rows")
{
    CHECK_THROWS_AS(parseMaze({ "###", "##" }), std::invalid_argument);
}