#pragma once

#include <cstddef>
#include <vector>
#include <string>

namespace maze {

    enum class Cell : unsigned char { Wall, Floor };

    struct GridPos {
        int x = 0;
        int y = 0;
    };

    inline bool operator==(GridPos a, GridPos b) { return a.x == b.x && a.y == b.y; }
    inline bool operator!=(GridPos a, GridPos b) { return !(a == b); }

    // A 2D grid of cells
    class Maze {
    public:
        // Starts as solid wall. The generator (later) carves corridors out of it.
        Maze(int width, int height);

        int width() const { return m_width; }
        int height() const { return m_height; }

        bool inBounds(GridPos p) const;

        Cell getCellAtPosition(GridPos p) const;
        void setCell(GridPos p, Cell cell);

        // Out of bounds counts as wall.
        bool isWall(GridPos p) const;

    private:
        std::size_t getArrayIndex(GridPos p) const;  // assumes inBounds(p)

        int m_width;
        int m_height;
        std::vector<Cell> m_cells;
    };

    /// Builds a maze from text: '#' is wall, anything else is floor.
    /// rows[y][x], so each string is one row along X, and the row index is grid y (world z).
    /// Throws std::invalid_argument if there are no rows or the rows have different lengths.
    Maze parseMaze(const std::vector<std::string>& rows);

    /// The reverse of parseMaze: '#' is wall, '.' is floor, one line per grid row.
    std::string toText(const Maze& maze);

} // namespace maze