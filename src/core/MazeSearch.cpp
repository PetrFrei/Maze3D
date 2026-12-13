#include "core/MazeSearch.h"

#include <array>
#include <queue>
#include <stdexcept>

namespace maze {

    namespace {
        // One square in each direction. (The generator steps by two, from room to room.)
        constexpr std::array<GridPos, 4> kSteps = { {
            { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 }
        } };
    } // namespace

    GridPos findFarthestCell(const Maze& maze, GridPos start)
    {
        if (maze.isWall(start)) {
            throw std::invalid_argument("findFarthestCell: start is a wall");
        }

        Maze unvisited = maze;   // a copy: visited squares are filled in with wall
        std::queue<GridPos> toVisit;

        unvisited.setCell(start, Cell::Wall);
        toVisit.push(start);

        GridPos last = start;
        while (!toVisit.empty()) {
            last = toVisit.front();
            toVisit.pop();

            for (const GridPos step : kSteps) {
                const GridPos next{ last.x + step.x, last.y + step.y };
                if (!unvisited.isWall(next)) {
                    unvisited.setCell(next, Cell::Wall);   // mark now, so it's queued only once
                    toVisit.push(next);
                }
            }
        }
        // BFS visits squares in order of distance, so the last one is the farthest.
        return last;
    }

    GridPos findOpenDirection(const Maze& maze, GridPos p)
    {
        for (const GridPos step : kSteps) {
            if (!maze.isWall({ p.x + step.x, p.y + step.y })) {
                return step;
            }
        }
        return { 1, 0 };
    }

} // namespace maze
