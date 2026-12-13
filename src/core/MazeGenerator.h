#pragma once

#include "core/Maze.h"

#include <cstdint>

namespace maze {

    /// Where the player starts. It exists in every maze, because the smallest has one room.
    constexpr GridPos kStartRoom{ 1, 1 };

    struct MazeConfig {
        int cellsX = 10;            // rooms along x (not grid squares)
        int cellsY = 10;            // rooms along y (world z)
        std::uint32_t seed = 0;
    };

    /// Carves a perfect maze (exactly one path between any two rooms) with an iterative
    /// depth-first search. The same config always gives the same maze.
    ///
    /// The grid is (2 * cellsX + 1) x (2 * cellsY + 1). Squares with both coordinates odd are
    /// rooms; the square between two neighbouring rooms is a wall that can be knocked out.
    /// Throws std::invalid_argument if there isn't at least one room in each direction.
    Maze generateMaze(const MazeConfig& config);

} // namespace maze
