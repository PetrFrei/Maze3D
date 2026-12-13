#include "app/Config.h"

#include <doctest/doctest.h>

#include <stdexcept>
#include <string>
#include <vector>

using namespace maze;

TEST_CASE("no options: the default size, and no help")
{
    const Config config = parseCommandLine({});
    CHECK(config.maze.cellsX == MazeConfig{}.cellsX);
    CHECK(config.maze.cellsY == MazeConfig{}.cellsY);
    CHECK_FALSE(config.showHelp);
}

TEST_CASE("width, height and seed end up in the right fields")
{
    // Three different values, so mixing up two fields would show.
    const Config config = parseCommandLine({ "--width", "40", "--height", "30", "--seed", "7" });
    CHECK(config.maze.cellsX == 40);
    CHECK(config.maze.cellsY == 30);
    CHECK(config.maze.seed == 7u);
}

TEST_CASE("--help asks for the help text")
{
    CHECK(parseCommandLine({ "--help" }).showHelp);
}

TEST_CASE("the size limits are inclusive, and one step past them is refused")
{
    for (const std::string option : { "--width", "--height" }) {
        CAPTURE(option);
        CHECK_NOTHROW(parseCommandLine({ option, "2" }));
        CHECK_NOTHROW(parseCommandLine({ option, "200" }));
        CHECK_THROWS_AS(parseCommandLine({ option, "1" }), std::invalid_argument);
        CHECK_THROWS_AS(parseCommandLine({ option, "201" }), std::invalid_argument);
    }
}

TEST_CASE("every 32-bit seed works, and a bigger one is refused, not cut off")
{
    CHECK(parseCommandLine({ "--seed", "0" }).maze.seed == 0u);
    CHECK(parseCommandLine({ "--seed", "4294967295" }).maze.seed == 4294967295u);
    CHECK_THROWS_AS(parseCommandLine({ "--seed", "4294967296" }), std::invalid_argument);
    CHECK_THROWS_AS(parseCommandLine({ "--seed", "-1" }), std::invalid_argument);
}

TEST_CASE("text that isn't a whole number is refused")
{
    for (const std::string value : { "abc", "", "12abc", "1.5", " 12", "99999999999999999999" }) {
        CAPTURE(value);
        CHECK_THROWS_AS(parseCommandLine({ "--width", value }), std::invalid_argument);
    }
}

TEST_CASE("a missing value and an unknown option are refused")
{
    CHECK_THROWS_AS(parseCommandLine({ "--width" }), std::invalid_argument);
    CHECK_THROWS_AS(parseCommandLine({ "--width", "--height", "5" }), std::invalid_argument);
    CHECK_THROWS_AS(parseCommandLine({ "--widht", "20" }), std::invalid_argument);
}
