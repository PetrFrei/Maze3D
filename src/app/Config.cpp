#include "app/Config.h"

#include "core/Random.h"

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <system_error>

namespace maze {

    namespace {
        constexpr int kMinCells = 2;     // with a single room, the start would also be the exit
        constexpr int kMaxCells = 200;   // keeps the mesh at a sensible size

        /// Turns the text after an option into a number, or throws if it isn't a whole
        /// number from min to max.
        ///
        /// Reads into long long, which is wide enough for both an int and a 32-bit seed, so
        /// the range is checked before the value is narrowed.
        long long parseNumber(const std::string& option, const std::string& text,
                              long long min, long long max)
        {
            long long value = 0;
            const char* const end = text.data() + text.size();
            const auto [stoppedAt, error] = std::from_chars(text.data(), end, value);

            // from_chars stops at the first character it can't use, so "12abc" gives 12
            // without an error. stoppedAt != end is what catches that.
            if (error != std::errc{} || stoppedAt != end || value < min || value > max) {
                throw std::invalid_argument(option + " must be a whole number from "
                    + std::to_string(min) + " to " + std::to_string(max) + ", got '" + text + "'");
            }
            return value;
        }
    } // namespace

    Config parseCommandLine(const std::vector<std::string>& args)
    {
        Config config;
        config.maze.seed = randomSeed();   // --seed replaces it

        for (std::size_t i = 0; i < args.size(); ++i) {
            const std::string& option = args[i];

            if (option == "--help") {
                config.showHelp = true;
                return config;
            }
            if (option != "--width" && option != "--height" && option != "--seed") {
                throw std::invalid_argument("Unknown option '" + option + "'");
            }

            // Every other option is followed by a value.
            if (i + 1 == args.size()) {
                throw std::invalid_argument(option + " needs a value");
            }
            ++i;
            const std::string& value = args[i];

            if (option == "--width") {
                config.maze.cellsX = static_cast<int>(parseNumber(option, value, kMinCells, kMaxCells));
            }
            else if (option == "--height") {
                config.maze.cellsY = static_cast<int>(parseNumber(option, value, kMinCells, kMaxCells));
            }
            else {
                config.maze.seed = static_cast<std::uint32_t>(
                    parseNumber(option, value, 0, std::numeric_limits<std::uint32_t>::max()));
            }
        }
        return config;
    }

    std::string usage()
    {
        // Built from the real limits and defaults, so the text can't go out of date.
        const MazeConfig defaults;
        const std::string range = std::to_string(kMinCells) + " to " + std::to_string(kMaxCells);

        return "Usage: maze_explorer [--width N] [--height N] [--seed N] [--help]\n"
               "  --width N    rooms from west to east   (" + range + ", default " + std::to_string(defaults.cellsX) + ")\n"
               "  --height N   rooms from north to south (" + range + ", default " + std::to_string(defaults.cellsY) + ")\n"
               "  --seed N     replay a maze: the seed is printed at startup (default: random)\n"
               "  --help       show this text\n"
               "\n"
               "Controls: WASD to walk, mouse to look, M to show or hide the map, Esc to quit\n";
    }

} // namespace maze
