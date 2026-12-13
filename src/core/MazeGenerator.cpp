#include "core/MazeGenerator.h"

#include "core/Random.h"

#include <array>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace maze {

    namespace {
        // Rooms are 2 squares apart: the square in between is the wall.
        constexpr std::array<GridPos, 4> kRoomSteps = { {
            { 2, 0 }, { -2, 0 }, { 0, 2 }, { 0, -2 }
        } };
    } // namespace

    Maze generateMaze(const MazeConfig& config)
    {
        if (config.cellsX <= 0 || config.cellsY <= 0) {
            throw std::invalid_argument("generateMaze: cellsX and cellsY must be positive");
        }

        Maze maze(2 * config.cellsX + 1, 2 * config.cellsY + 1);   // starts as solid wall
        Random random(config.seed);

        // The path from the first room to where we are now.
        std::vector<GridPos> path;

        const GridPos start{ 1, 1 };
        maze.setCell(start, Cell::Floor);
        path.push_back(start);

        while (!path.empty()) {
            const GridPos current = path.back();

            // A room that is still wall hasn't been visited yet, so no separate "visited" grid.
            // inBounds is needed because isWall is also true outside the grid.
            std::array<GridPos, 4> unvisited{};
            int count = 0;
            for (const GridPos step : kRoomSteps) {
                const GridPos room{ current.x + step.x, current.y + step.y };
                if (maze.inBounds(room) && maze.isWall(room)) {
                    unvisited[static_cast<std::size_t>(count)] = room;
                    ++count;
                }
            }

            if (count == 0) {
                path.pop_back();   // dead end: go back one room and try again from there
                continue;
            }

            const GridPos next = unvisited[static_cast<std::size_t>(random.below(count))];
            const GridPos wallBetween{ (current.x + next.x) / 2, (current.y + next.y) / 2 };
            maze.setCell(wallBetween, Cell::Floor);
            maze.setCell(next, Cell::Floor);
            path.push_back(next);
        }
        return maze;
    }

} // namespace maze
