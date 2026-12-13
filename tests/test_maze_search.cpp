#include "core/MazeGenerator.h"
#include "core/MazeSearch.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

using namespace maze;

namespace {
    /// Distances worked out without BFS, so the test doesn't repeat the code it checks:
    /// keep lowering each square to "best neighbour + 1" until nothing changes.
    std::vector<int> slowDistances(const Maze& m, GridPos start)
    {
        constexpr int kFar = 1000000;
        const auto index = [&m](int x, int y) { return static_cast<std::size_t>(y * m.width() + x); };
        std::vector<int> dist(static_cast<std::size_t>(m.width() * m.height()), kFar);
        dist[index(start.x, start.y)] = 0;

        // The outer ring is wall in every maze used here, so x - 1 etc. stay inside the grid.
        for (bool changed = true; changed;) {
            changed = false;
            for (int y = 1; y < m.height() - 1; ++y) {
                for (int x = 1; x < m.width() - 1; ++x) {
                    if (m.isWall({ x, y })) continue;
                    const int best = 1 + std::min({ dist[index(x - 1, y)], dist[index(x + 1, y)],
                                                    dist[index(x, y - 1)], dist[index(x, y + 1)] });
                    if (best < dist[index(x, y)]) {
                        dist[index(x, y)] = best;
                        changed = true;
                    }
                }
            }
        }
        for (int& d : dist) if (d == kFar) d = -1;   // walls
        return dist;
    }
}

TEST_CASE("the farthest square is measured by walking, not in a straight line")
{
    // (1,3) is right below the start, but it's the end of the corridor.
    const Maze m = parseMaze({
        "#######",
        "#.....#",
        "#####.#",
        "#.....#",
        "#######" });
    CHECK(findFarthestCell(m, { 1, 1 }) == GridPos{ 1, 3 });
}

TEST_CASE("with a loop, the shortest way round counts")
{
    // A ring. A depth-first walk would end right next to the start; the farthest is opposite.
    const Maze m = parseMaze({
        "#######",
        "#.....#",
        "#.###.#",
        "#.....#",
        "#######" });
    CHECK(findFarthestCell(m, { 1, 1 }) == GridPos{ 5, 3 });
}

TEST_CASE("in a generated maze the exit is a room, and nothing is farther away")
{
    for (std::uint32_t seed = 0; seed < 50; ++seed) {
        CAPTURE(seed);
        const Maze m = generateMaze({ 7, 4, seed });
        const GridPos exit = findFarthestCell(m, kStartRoom);

        CHECK(exit.x % 2 == 1);
        CHECK(exit.y % 2 == 1);

        const std::vector<int> dist = slowDistances(m, kStartRoom);
        const int exitDistance = dist[static_cast<std::size_t>(exit.y * m.width() + exit.x)];
        CHECK(exitDistance == *std::max_element(dist.begin(), dist.end()));
    }
}

TEST_CASE("findFarthestCell: nowhere to go, and a start inside a wall")
{
    const Maze m = generateMaze({ 1, 1, 0 });
    CHECK(findFarthestCell(m, { 1, 1 }) == GridPos{ 1, 1 });
    CHECK_THROWS_AS(findFarthestCell(m, { 0, 0 }), std::invalid_argument);
}

TEST_CASE("findOpenDirection points at the only open neighbour")
{
    CHECK(findOpenDirection(parseMaze({ "###", "#..", "###" }), { 1, 1 }) == GridPos{ 1, 0 });
    CHECK(findOpenDirection(parseMaze({ "###", "..#", "###" }), { 1, 1 }) == GridPos{ -1, 0 });
    CHECK(findOpenDirection(parseMaze({ "###", "#.#", "#.#" }), { 1, 1 }) == GridPos{ 0, 1 });
    CHECK(findOpenDirection(parseMaze({ "#.#", "#.#", "###" }), { 1, 1 }) == GridPos{ 0, -1 });
}
