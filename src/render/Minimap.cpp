#include "render/Minimap.h"

#include "geometry/MazeMeshBuilder.h"
#include "geometry/Primitives.h"
#include "render/Shader.h"

#include <GL/glew.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>

#include <algorithm>
#include <cmath>

namespace maze {

    namespace {
        constexpr float kSizeFraction = 0.35f;  // the map's longer side, as a share of the window's shorter side
        constexpr int   kMarginPx = 16;         // gap to the window's edges
        constexpr float kMinMarkerPx = 8.0f;    // so the player and the exit stay visible on a huge maze

        constexpr glm::vec3 kBackgroundColor{ 0.08f, 0.08f, 0.10f };   // the floor
        constexpr glm::vec3 kWallColor{ 0.70f, 0.66f, 0.60f };
        constexpr glm::vec3 kExitColor{ 0.15f, 0.90f, 0.35f };         // the same green as the glow
        constexpr glm::vec3 kPlayerColor{ 1.00f, 0.80f, 0.20f };

        /// Draws `mesh` in one colour. `transform` takes it all the way to clip space.
        void drawFlat(const Shader& shader, const Mesh& mesh, const glm::mat4& transform, const glm::vec3& color)
        {
            shader.setMat4("uTransform", transform);
            shader.setVec3("uColor", color);
            mesh.draw();
        }
    } // namespace

    Minimap::Minimap(const Maze& maze, GridPos exit)
        : m_mazeWidth(maze.width())
        , m_mazeHeight(maze.height())
        , m_exit(exit)
        , m_walls(buildMinimapWallMesh(maze))
        , m_quad(makeQuad())
        , m_arrow(makeArrow())
    {
    }

    void Minimap::draw(const Shader& shader, int framebufferWidth, int framebufferHeight,
                       glm::vec2 player, float yawDeg) const
    {
        const float width = static_cast<float>(m_mazeWidth);
        const float height = static_cast<float>(m_mazeHeight);

        // --- Where: the top-right corner, with square cells whatever the maze's shape ---
        const float shorterSide = static_cast<float>(std::min(framebufferWidth, framebufferHeight));
        const float cellPx = kSizeFraction * shorterSide / std::max(width, height);
        const int mapWidthPx = std::max(1, static_cast<int>(std::lround(width * cellPx)));
        const int mapHeightPx = std::max(1, static_cast<int>(std::lround(height * cellPx)));

        // The viewport maps NDC -1..1 onto this rectangle of pixels. GL's y = 0 is the BOTTOM row.
        glViewport(framebufferWidth - kMarginPx - mapWidthPx, framebufferHeight - kMarginPx - mapHeightPx,
                   mapWidthPx, mapHeightPx);

        // --- How: orthographic, one unit = one square, no perspective ---
        // (left, right, bottom, top). bottom = height puts row 0 at the top, like the printed map.
        // Seen from above with x to the right, world z does point down the screen, so it is not mirrored.
        const glm::mat4 projection = glm::ortho(0.0f, width, height, 0.0f);

        glDisable(GL_DEPTH_TEST);   // flat 2D: whatever is drawn later is on top (painter's order)
        glDisable(GL_CULL_FACE);    // the flipped y turns counter-clockwise into clockwise

        shader.use();
        shader.setFloat("uAlpha", 1.0f);   // opaque; blending is off anyway

        // The quad spans -1..1, so half the size scales it to the whole map.
        const glm::vec3 centre{ width * 0.5f, height * 0.5f, 0.0f };
        drawFlat(shader, m_quad,
                 projection * glm::scale(glm::translate(glm::mat4{ 1.0f }, centre), { width * 0.5f, height * 0.5f, 1.0f }),
                 kBackgroundColor);

        drawFlat(shader, m_walls, projection, kWallColor);   // already in map units

        // At least one square, and at least kMinMarkerPx on screen.
        const float markerSize = std::max(1.0f, kMinMarkerPx / cellPx);

        const glm::vec3 exitCentre{ static_cast<float>(m_exit.x) + 0.5f, static_cast<float>(m_exit.y) + 0.5f, 0.0f };
        drawFlat(shader, m_quad,
                 projection * glm::scale(glm::translate(glm::mat4{ 1.0f }, exitCentre), glm::vec3{ markerSize * 0.5f }),
                 kExitColor);

        // Read right to left: size it, turn it to face where the camera faces, move it to the player.
        // Rotating (1, 0) by yaw gives (cos yaw, sin yaw), the same as Camera::flatForward() on (x, z).
        const glm::mat4 arrow =
            glm::translate(glm::mat4{ 1.0f }, glm::vec3{ player, 0.0f }) *
            glm::rotate(glm::mat4{ 1.0f }, glm::radians(yawDeg), glm::vec3{ 0.0f, 0.0f, 1.0f }) *
            glm::scale(glm::mat4{ 1.0f }, glm::vec3{ markerSize });
        drawFlat(shader, m_arrow, projection * arrow, kPlayerColor);

        // Back to what the 3D pass and the fade overlay expect.
        glEnable(GL_CULL_FACE);
        glEnable(GL_DEPTH_TEST);
        glViewport(0, 0, framebufferWidth, framebufferHeight);
    }

} // namespace maze
