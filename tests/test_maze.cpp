#include <doctest/doctest.h>

#include "core/Maze.h"

#include <stdexcept>

using maze::Cell;
using maze::GridPos;
using maze::Maze;

TEST_CASE("a new maze has the requested size and is solid wall")
{
    Maze m(5, 3);
    CHECK(m.width() == 5);
    CHECK(m.height() == 3);

    for (int y = 0; y < m.height(); ++y)
        for (int x = 0; x < m.width(); ++x)
            CHECK(m.getCellAtPosition({ x, y }) == Cell::Wall);
}

TEST_CASE("setCell then getCellAtPosition returns the cell and touches nothing else")
{
    Maze m(5, 3);  // deliberately not square
    m.setCell({ 3, 1 }, Cell::Floor);

    CHECK(m.getCellAtPosition({ 3, 1 }) == Cell::Floor);
    CHECK_FALSE(m.isWall({ 3, 1 }));
    CHECK(m.getCellAtPosition({ 1, 1 }) == Cell::Wall);  // neighbours untouched
    CHECK(m.getCellAtPosition({ 3, 0 }) == Cell::Wall);
}

TEST_CASE("out of bounds counts as wall")
{
    Maze m(3, 3);
    for (int z = 0; z < 3; ++z)
        for (int x = 0; x < 3; ++x)
            m.setCell({ x, z }, Cell::Floor);  // all floor, so any wall must come from outside

    CHECK_FALSE(m.inBounds({ -1, 0 }));
    CHECK(m.isWall({ -1, 0 }));
    CHECK(m.isWall({ 3, 0 }));
    CHECK(m.isWall({ 0, -1 }));
    CHECK(m.isWall({ 0, 3 }));
    CHECK_FALSE(m.isWall({ 2, 2 }));  // the last in-bounds cell is still floor
}

TEST_CASE("getCellAtPosition and setCell reject positions outside the grid")
{
    Maze m(3, 3);
    CHECK_THROWS_AS(m.getCellAtPosition({ 3, 0 }), std::out_of_range);
    CHECK_THROWS_AS(m.setCell({ 0, -1 }, Cell::Floor), std::out_of_range);
}

TEST_CASE("toText writes one line per row, '#' for wall and '.' for floor")
{
    const Maze m = maze::parseMaze({ "##.#",
                                     "#..#" });   // not symmetric: catches swapped axes
    CHECK(maze::toText(m) == "##.#\n#..#\n");
}

TEST_CASE("a maze must have a positive size")
{
    CHECK_THROWS_AS(Maze(0, 5), std::invalid_argument);
    CHECK_THROWS_AS(Maze(5, -1), std::invalid_argument);
}