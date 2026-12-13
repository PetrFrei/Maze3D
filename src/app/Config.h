#pragma once

#include "core/MazeGenerator.h"

#include <string>
#include <vector>

namespace maze {

    /// What the user asked for on the command line.
    struct Config {
        MazeConfig maze;
        bool showHelp = false;
    };

    /// Reads --width N, --height N, --seed N and --help. args doesn't include the program name.
    /// Without --seed, the seed is random.
    /// Throws std::invalid_argument, with a message meant for the user, if anything is wrong.
    Config parseCommandLine(const std::vector<std::string>& args);

    /// The help text.
    std::string usage();

} // namespace maze
