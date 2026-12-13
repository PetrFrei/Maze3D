#include "app/Application.h"
#include "app/Config.h"

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
    // Its own try block: a typing mistake gets the usage text, a crash in the game doesn't.
    maze::Config config;
    try {
        // argv[0] is the program name, so the options start at argv + 1.
        config = maze::parseCommandLine(std::vector<std::string>(argv + 1, argv + argc));
    }
    catch (const std::invalid_argument& e) {
        std::fprintf(stderr, "%s\n\n%s", e.what(), maze::usage().c_str());
        return EXIT_FAILURE;
    }

    if (config.showHelp) {
        std::printf("%s", maze::usage().c_str());
        return EXIT_SUCCESS;
    }

    try {
        maze::Application app(config.maze);
        app.run();
    }
    catch (const std::exception& e) {
        std::fprintf(stderr, "Fatal error: %s\n", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
