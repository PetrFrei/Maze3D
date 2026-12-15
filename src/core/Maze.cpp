#include "core/Maze.h"

#include <stdexcept>

namespace maze {

    Maze::Maze(int width, int height)
        : m_width(width)
        , m_height(height)
    {
        if (width <= 0 || height <= 0)
            throw std::invalid_argument("Maze: width and height must be positive");
        m_cells.assign(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), Cell::Wall);
    }

    bool Maze::inBounds(GridPos p) const
    {
        return p.x >= 0 && p.x < m_width && p.y >= 0 && p.y < m_height;
    }

    std::size_t Maze::getArrayIndex(GridPos p) const
    {
        return static_cast<std::size_t>(p.y) * static_cast<std::size_t>(m_width)
            + static_cast<std::size_t>(p.x);
    }

    Cell Maze::getCellAtPosition(GridPos p) const
    {
        if (!inBounds(p))
            throw std::out_of_range("Maze::getCellAtPosition: position outside the grid");
        return m_cells[getArrayIndex(p)];
    }

    void Maze::setCell(GridPos p, Cell cell)
    {
        if (!inBounds(p))
            throw std::out_of_range("Maze::setCell: position outside the grid");
        m_cells[getArrayIndex(p)] = cell;
    }

    bool Maze::isWall(GridPos p) const
    {
        return !inBounds(p) || m_cells[getArrayIndex(p)] == Cell::Wall;
    }

    Maze parseMaze(const std::vector<std::string>& rows)
    {
        if (rows.empty() || rows.front().empty()) {
            throw std::invalid_argument("parseMaze: empty maze");
        }
        const int width = static_cast<int>(rows.front().size());
        const int height = static_cast<int>(rows.size());

        //Start with fully filled maze
        Maze maze(width, height);
        for (int y = 0; y < height; ++y) {
            const std::string& row = rows[static_cast<std::size_t>(y)];
            if (static_cast<int>(row.size()) != width) {
                throw std::invalid_argument("parseMaze: rows have different lengths");
            }
            for (int x = 0; x < width; ++x) {
                if (row[static_cast<std::size_t>(x)] != '#') {
                    maze.setCell({ x, y }, Cell::Floor);
                }
            }
        }
        return maze;
    }

    std::string toText(const Maze& maze)
    {
        std::string text;
        for (int y = 0; y < maze.height(); ++y) {
            for (int x = 0; x < maze.width(); ++x) {
                text += maze.isWall({ x, y }) ? '#' : '.';
            }
            text += '\n';
        }
        return text;
    }

} // namespace maze