#pragma once

#include "core/Maze.h"
#include "geometry/MeshData.h"

namespace maze {

    /// Builds every visible wall face of the maze into ONE mesh, in world space.
    /// Cell (x, y) covers [x, x+1] × [y, y+1] on the XZ plane (grid y = world z).
    /// Walls go from world y = 0 up to wallHeight. A side of a wall cell gets
    /// a face only if the neighbour on that side is floor.
    [[nodiscard]] MeshData buildWallMesh(const Maze& maze, float wallHeight = 1.0f);

} // namespace maze