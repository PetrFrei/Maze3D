#include "core/MazeGenerator.h"
#include "core/Random.h"
#include "world/Collision.h"

#include <doctest/doctest.h>

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace maze;
using doctest::Approx;

namespace {
    constexpr float kRadius = 0.2f;

    /// One open square in the middle. Its walls are at 1 and 2 on both axes.
    Maze singleRoom() { return parseMaze({ "###", "#.#", "###" }); }

    /// Distance from p to the nearest wall, checking every square of the maze.
    float distanceToNearestWall(const Maze& m, glm::vec2 p)
    {
        float nearest = 1000.0f;
        for (int y = 0; y < m.height(); ++y) {
            for (int x = 0; x < m.width(); ++x) {
                if (!m.isWall({ x, y })) continue;
                const glm::vec2 corner{ static_cast<float>(x), static_cast<float>(y) };
                nearest = std::min(nearest, glm::distance(p, glm::clamp(p, corner, corner + 1.0f)));
            }
        }
        return nearest;
    }
}

TEST_CASE("with no wall near, the whole movement happens")
{
    const Maze m = parseMaze({ "#####", "#...#", "#...#", "#...#", "#####" });
    const glm::vec2 p = resolveMovement(m, { 2.5f, 2.5f }, { 0.3f, -0.4f }, kRadius);
    CHECK(p.x == Approx(2.8f));
    CHECK(p.y == Approx(2.1f));
}

TEST_CASE("the circle stops one radius from the wall, in all four directions")
{
    const Maze m = singleRoom();
    const glm::vec2 middle{ 1.5f, 1.5f };
    CHECK(resolveMovement(m, middle, { 0.9f, 0.0f }, kRadius).x == Approx(2.0f - kRadius));
    CHECK(resolveMovement(m, middle, { -0.9f, 0.0f }, kRadius).x == Approx(1.0f + kRadius));
    CHECK(resolveMovement(m, middle, { 0.0f, 0.9f }, kRadius).y == Approx(2.0f - kRadius));
    CHECK(resolveMovement(m, middle, { 0.0f, -0.9f }, kRadius).y == Approx(1.0f + kRadius));
}

TEST_CASE("walking diagonally into a wall slides along it at full speed")
{
    // A hundred corridors, so the walls are at many different coordinates: whether rounding
    // leaves the circle a hair inside the wall depends on the exact numbers.
    std::vector<std::string> rows(201, std::string(22, '#'));
    for (std::size_t y = 1; y < rows.size(); y += 2) rows[y] = "#" + std::string(20, '.') + "#";
    const Maze m = parseMaze(rows);

    for (int y = 1; y < m.height(); y += 2) {
        for (const float side : { -0.05f, 0.05f }) {
            CAPTURE(y);
            CAPTURE(side);
            const float top = static_cast<float>(y);
            glm::vec2 p{ 1.5f, top + 0.5f };
            int heldBack = 0;
            for (int step = 0; step < 360; ++step) {
                const glm::vec2 next = resolveMovement(m, p, { 0.05f, side }, kRadius);
                if (next.x != p.x + 0.05f) ++heldBack;
                p = next;
            }
            CHECK(heldBack == 0);
            const float expected = side < 0.0f ? top + kRadius : top + 1.0f - kRadius;
            CHECK(std::abs(p.y - expected) < 0.0011f);   // the tolerance, plus rounding
        }
    }
}

TEST_CASE("a corner is round: the circle stops when its edge touches it")
{
    // The centre passes 0.1 above the corner at (2, 2), so it's less than one radius back in x.
    const Maze m = parseMaze({ "####", "#..#", "#.##", "####" });
    const glm::vec2 p = resolveMovement(m, { 1.5f, 2.1f }, { 0.0f, -0.2f }, kRadius);   // up to y = 1.9
    CHECK(p.y == Approx(1.9f));
    const glm::vec2 stopped = resolveMovement(m, p, { 0.5f, 0.0f }, kRadius);
    CHECK(stopped.x < 2.0f);
    CHECK(stopped.x > 2.0f - kRadius);
    CHECK(glm::distance(stopped, glm::vec2{ 2.0f, 2.0f }) == Approx(kRadius));
}

TEST_CASE("grazing a corner never pushes the circle backwards")
{
    // The circle only just touches the corner at (2, 2), by about the size of the tolerance.
    const Maze m = parseMaze({ "####", "#..#", "#.##", "####" });
    const glm::vec2 start{ 1.985f, 1.8011f };
    CHECK(resolveMovement(m, start, { 0.012f, 0.0f }, kRadius).x >= start.x);
}

TEST_CASE("the edge of the grid stops the circle even without a wall there")
{
    const Maze m = parseMaze({ "...", "...", "..." });
    CHECK(resolveMovement(m, { 0.5f, 1.5f }, { -0.9f, 0.0f }, kRadius).x == Approx(kRadius));
    CHECK(resolveMovement(m, { 2.5f, 1.5f }, { 0.9f, 0.0f }, kRadius).x == Approx(3.0f - kRadius));
    CHECK(resolveMovement(m, { 1.5f, 0.5f }, { 0.0f, -0.9f }, kRadius).y == Approx(kRadius));
    CHECK(resolveMovement(m, { 1.5f, 2.5f }, { 0.0f, 0.9f }, kRadius).y == Approx(3.0f - kRadius));
}

TEST_CASE("a long random walk never gets into a wall, and never gets stuck")
{
    const Maze m = generateMaze({ 4, 4, 7 });
    Random random(1);
    glm::vec2 p{ 1.5f, 1.5f };
    glm::vec2 delta{ 0.0f };
    float nearest = 1000.0f;
    std::set<std::pair<int, int>> visited;

    for (int step = 0; step < 100000; ++step) {
        if (step % 20 == 0) {   // a new direction every 20 steps
            const float angle = glm::radians(static_cast<float>(random.below(360)));
            delta = 0.15f * glm::vec2{ std::cos(angle), std::sin(angle) };   // the longest step in the game
        }
        p = resolveMovement(m, p, delta, kRadius);
        nearest = std::min(nearest, distanceToNearestWall(m, p));
        visited.insert({ static_cast<int>(p.x), static_cast<int>(p.y) });
    }
    CHECK(nearest >= kRadius - 0.002f);
    CHECK(visited.size() == 4 * 4 + (4 * 4 - 1));   // every floor square of a perfect maze
}
