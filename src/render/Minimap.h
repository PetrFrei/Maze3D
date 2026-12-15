#pragma once

#include "core/Maze.h"
#include "render/Mesh.h"

#include <glm/vec2.hpp>

namespace maze {

    class Shader;

    /// A top-down map of one maze in the top-right corner of the screen: walls, the exit and
    /// the player as an arrow. Owns its meshes (RAII, move-only like Mesh), so it is built
    /// and replaced together with the maze it shows.
    class Minimap
    {
    public:
        Minimap(const Maze& maze, GridPos exit);

        /// Draws over whatever is on screen. `shader` is the flat-colour overlay shader.
        /// `player` is the position on the ground (x = world x, y = world z), like resolveMovement.
        /// Leaves the viewport, depth test and culling as the 3D pass expects them.
        void draw(const Shader& shader, int framebufferWidth, int framebufferHeight,
                  glm::vec2 player, float yawDeg) const;

    private:
        int     m_mazeWidth;
        int     m_mazeHeight;
        GridPos m_exit;
        Mesh    m_walls;   // every wall square, in map units (one unit per square)
        Mesh    m_quad;    // -1..1, scaled into place for the background and the exit
        Mesh    m_arrow;   // the player, pointing along +x before it is rotated
    };

} // namespace maze
