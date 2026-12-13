#pragma once

#include "core/Maze.h"

#include <glm/vec2.hpp>

namespace maze {

    /// Moves a circle by delta, stopping at walls and sliding along them.
    /// Returns the new position.
    ///
    /// Works on the ground plane in world units: x is world x, y is world z (like GridPos).
    /// The start must not overlap a wall, radius must be below 0.5 (so the player fits in a
    /// corridor), and delta must be shorter than one square (so no wall can be jumped over).
    glm::vec2 resolveMovement(const Maze& maze, glm::vec2 position, glm::vec2 delta, float radius);

} // namespace maze
