# Strict warnings for our own code only.
add_library(maze_warnings INTERFACE)

if(MSVC)
    target_compile_options(maze_warnings INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(maze_warnings INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
endif()
