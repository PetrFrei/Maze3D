#pragma once

#include "core/Maze.h"
#include "geometry/MeshData.h"

namespace maze {

    /// Builds every visible wall face of the maze into ONE mesh, in world space.
    /// Cell (x, y) covers [x, x+1] × [y, y+1] on the XZ plane (grid y = world z).
    /// Walls go from world y = 0 up to wallHeight. A side of a wall cell gets
    /// a face only if the neighbour on that side is floor.
    [[nodiscard]] MeshData buildWallMesh(const Maze& maze, float wallHeight = 1.0f);

    /// One quad over the whole grid at y = 0, facing up.
    [[nodiscard]] MeshData buildFloorMesh(const Maze& maze);

    /// One quad over the whole grid at y = height, facing down.
    /// Pass the same height as for the walls so they meet.
    [[nodiscard]] MeshData buildCeilingMesh(const Maze& maze, float height = 1.0f);

    /// One quad over the exit square, facing up, lifted slightly above the floor so the two
    /// never tie in the depth test (z-fighting). Its UVs line up with the floor's, so the
    /// floor's texture continues across it without a seam.
    [[nodiscard]] MeshData buildExitMarkerMesh(GridPos exit);

    /// The walls for the minimap: flat in the XY plane at z = 0, one unit per square,
    /// x = grid x and y = grid y (world z). Each unbroken run of wall squares in a row is
    /// ONE quad, so a long wall costs 4 vertices instead of 4 per square.
    [[nodiscard]] MeshData buildMinimapWallMesh(const Maze& maze);

} // namespace maze