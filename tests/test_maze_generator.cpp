#include "core/MazeGenerator.h"

#include <doctest/doctest.h>

#include <cstdint>
#include <queue>
#include <stdexcept>

using namespace maze;

namespace {
    bool sameCells(const Maze& a, const Maze& b)
    {
        if (a.width() != b.width() || a.height() != b.height()) return false;
        for (int y = 0; y < a.height(); ++y)
            for (int x = 0; x < a.width(); ++x)
                if (a.isWall({ x, y }) != b.isWall({ x, y })) return false;
        return true;
    }

    int countFloor(const Maze& m)
    {
        int count = 0;
        for (int y = 0; y < m.height(); ++y)
            for (int x = 0; x < m.width(); ++x)
                if (!m.isWall({ x, y })) ++count;
        return count;
    }

    /// Breadth-first flood fill: how many floor squares can be walked to from start.
    int countReachable(const Maze& m, GridPos start)
    {
        Maze seen(m.width(), m.height());   // Floor = already seen
        std::queue<GridPos> frontier;
        seen.setCell(start, Cell::Floor);
        frontier.push(start);

        int count = 0;
        while (!frontier.empty()) {
            const GridPos p = frontier.front();
            frontier.pop();
            ++count;
            for (const GridPos next : { GridPos{ p.x + 1, p.y }, GridPos{ p.x - 1, p.y },
                                        GridPos{ p.x, p.y + 1 }, GridPos{ p.x, p.y - 1 } }) {
                if (!m.isWall(next) && seen.isWall(next)) {
                    seen.setCell(next, Cell::Floor);
                    frontier.push(next);
                }
            }
        }
        return count;
    }
}

TEST_CASE("generated grid is 2n + 1 in each direction")
{
    const Maze m = generateMaze({ 7, 4, 1 });   // non-square: catches swapped axes
    CHECK(m.width() == 15);
    CHECK(m.height() == 9);
}

TEST_CASE("the outer ring is wall")
{
    const Maze m = generateMaze({ 7, 4, 1 });
    for (int x = 0; x < m.width(); ++x) {
        CHECK(m.isWall({ x, 0 }));
        CHECK(m.isWall({ x, m.height() - 1 }));
    }
    for (int y = 0; y < m.height(); ++y) {
        CHECK(m.isWall({ 0, y }));
        CHECK(m.isWall({ m.width() - 1, y }));
    }
}

TEST_CASE("the seed decides the maze")
{
    const Maze m = generateMaze({ 10, 10, 42 });
    CHECK(sameCells(m, generateMaze({ 10, 10, 42 })));
    CHECK_FALSE(sameCells(m, generateMaze({ 10, 10, 43 })));
}

TEST_CASE("the maze is perfect: every room is open, connected, and there are no loops")
{
    constexpr int kCellsX = 7;
    constexpr int kCellsY = 4;
    constexpr int kRooms = kCellsX * kCellsY;

    for (std::uint32_t seed = 0; seed < 50; ++seed) {
        CAPTURE(seed);   // printed if a check below fails
        const Maze m = generateMaze({ kCellsX, kCellsY, seed });

        for (int y = 1; y < m.height(); y += 2)
            for (int x = 1; x < m.width(); x += 2)
                REQUIRE_FALSE(m.isWall({ x, y }));

        // Connecting n rooms without a loop takes exactly n - 1 openings (a spanning tree).
        CHECK(countFloor(m) == kRooms + (kRooms - 1));
        CHECK(countReachable(m, { 1, 1 }) == countFloor(m));
    }
}

TEST_CASE("the smallest maze is one room")
{
    const Maze m = generateMaze({ 1, 1, 0 });
    CHECK(countFloor(m) == 1);
    CHECK_FALSE(m.isWall({ 1, 1 }));
}

TEST_CASE("a big maze doesn't overflow the stack")
{
    const Maze m = generateMaze({ 500, 500, 3 });
    CHECK(countReachable(m, { 1, 1 }) == 2 * 500 * 500 - 1);
}

TEST_CASE("generateMaze rejects a size without rooms")
{
    CHECK_THROWS_AS(generateMaze({ 0, 5, 1 }), std::invalid_argument);
    CHECK_THROWS_AS(generateMaze({ 5, -1, 1 }), std::invalid_argument);
}
