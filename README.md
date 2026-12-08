# Maze explorer

A small first-person 3D maze explorer. A new maze is generated procedurally every run.



Written in C++17 with OpenGL 3.3 core, GLFW, GLEW and GLM.



\## Building



Requirements: CMake >= 3.25 and a C++17 compiler (MSVC 2022+, GCC 9+, Clang 10+).



cmake -B build

cmake --build build --config Release

ctest --test-dir build -C Release --output-on-failure



To run it:



build/Release/maze\_explorer.exe            # Visual Studio (multi-config) generators

build/maze\_explorer.exe                    # single-config generators (Makefiles)



