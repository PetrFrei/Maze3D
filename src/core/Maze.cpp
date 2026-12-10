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
            throw std::out_of_range("Maze::set: position outside the grid");
        m_cells[getArrayIndex(p)] = cell;
    }

    bool Maze::isWall(GridPos p) const
    {
        return !inBounds(p) || m_cells[getArrayIndex(p)] == Cell::Wall;
    }

} // namespace maze