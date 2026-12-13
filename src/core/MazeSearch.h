#pragma once

#include "core/Maze.h"

namespace maze {

    /// The floor square with the longest shortest path from start (breadth-first search).
    /// Returns start itself if nothing else can be reached.
    /// Throws std::invalid_argument if start is a wall.
    GridPos findFarthestCell(const Maze& maze, GridPos start);

    /// A one-square step from p to a neighbouring floor square, for example { 1, 0 }.
    /// If all four neighbours are walls, returns { 1, 0 }: there is no better answer.
    GridPos findOpenDirection(const Maze& maze, GridPos p);

} // namespace maze
