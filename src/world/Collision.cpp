#include "world/Collision.h"

#include <glm/common.hpp>
#include <glm/geometric.hpp>

#include <algorithm>
#include <cmath>

namespace maze {

    namespace {
        // Overlaps smaller than this are ignored. After touching a wall, rounding can leave the
        // circle a hair too close. Without the tolerance, the next step along that wall would
        // count as a collision, and the player would stick to it.
        constexpr float kTolerance = 0.001f;

        /// Moves along one axis only (0 = x, 1 = y) and stops at the first wall.
        /// The result is always between the start and the place we wanted to reach.
        glm::vec2 moveAlongAxis(const Maze& maze, glm::vec2 from, int axis, float distance, float radius)
        {
            const int otherAxis = 1 - axis;
            const float touching = radius - kTolerance;

            glm::vec2 to = from;
            to[axis] += distance;

            // radius < 1, so only the square we're in and the 8 around it can be touched.
            const int centreX = static_cast<int>(std::floor(to.x));
            const int centreY = static_cast<int>(std::floor(to.y));

            for (int y = centreY - 1; y <= centreY + 1; ++y) {
                for (int x = centreX - 1; x <= centreX + 1; ++x) {
                    if (!maze.isWall({ x, y })) continue;

                    // The point of the wall square that is closest to the circle's centre.
                    const glm::vec2 wallMin{ static_cast<float>(x), static_cast<float>(y) };
                    const glm::vec2 wallMax = wallMin + 1.0f;
                    const glm::vec2 gap = to - glm::clamp(to, wallMin, wallMax);
                    if (glm::dot(gap, gap) >= touching * touching) continue;

                    // Pythagoras: how far back along this axis the centre must be for the
                    // distance to be exactly radius. Next to a flat side that is radius itself;
                    // at a corner it's less, because part of the distance is on the other axis.
                    const float back = std::sqrt(radius * radius - gap[otherAxis] * gap[otherAxis]);

                    // We were clear of the wall before this step, so the wall is ahead of us.
                    // Step back from its near side, but never further than where we started.
                    to[axis] = distance > 0.0f
                        ? std::max(from[axis], wallMin[axis] - back)
                        : std::min(from[axis], wallMax[axis] + back);
                }
            }
            return to;
        }
    } // namespace

    glm::vec2 resolveMovement(const Maze& maze, glm::vec2 position, glm::vec2 delta, float radius)
    {
        // One axis at a time: a wall that blocks x leaves the y part alone. That is the sliding.
        position = moveAlongAxis(maze, position, 0, delta.x, radius);
        position = moveAlongAxis(maze, position, 1, delta.y, radius);
        return position;
    }

} // namespace maze
