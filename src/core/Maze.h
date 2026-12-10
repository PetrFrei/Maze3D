#pragma once

#include <cstddef>
#include <vector>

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

} // namespace maze