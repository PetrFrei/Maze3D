# Maze Explorer

A first-person 3D maze explorer. Every run generates a new maze: walk it with WASD and the mouse, find the glowing green exit, and a new maze fades in.

Written in C++17 with OpenGL 3.3 core, GLFW, GLEW, GLM and stb_image. Unit tests use doctest.

![A corridor of the maze, with the minimap in the top-right corner](docs/screenshot.jpg)

## Features

- A procedural maze (depth-first search) from a seed, so any maze can be replayed.
- Walls with collision and sliding. The player can never leave the maze.
- Textured walls, floor and ceiling. A torch-like light at the player, and fog.
- An exit placed as far from the start as possible. Reaching it fades to white and builds a new maze.
- A minimap (M) with the walls, the exit and the player's position and facing.
- Maze size and seed set from the command line.

## Building

You need CMake 3.25 or newer and a C++17 compiler. The dependencies (GLFW, GLEW, GLM, stb, doctest) are downloaded at configure time, so nothing else has to be installed.

```
cmake -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

In Visual Studio you can also use **File → Open → Folder** on the project, or open the generated solution in `build/` (`MazeExplorer.slnx` with Visual Studio 2026), where `maze_explorer` is the startup project.

It was developed and tested on Windows 11 with Visual Studio 2026 (MSVC, `/W4 /permissive-`, zero warnings). The CMake setup also carries the GCC and Clang warning flags, but those compilers haven't been tried.

## Running

```
build/Release/maze_explorer.exe                 # Visual Studio (multi-config) generators
build/maze_explorer                             # single-config generators (Makefiles, Ninja)
```

| Option | Meaning |
|---|---|
| `--width N` | rooms from west to east, 2 to 200, default 10 |
| `--height N` | rooms from north to south, 2 to 200, default 10 |
| `--seed N` | replay a maze; the seed is printed at startup (default: random) |
| `--help` | show the options |

| Key | Action |
|---|---|
| W A S D | walk and strafe |
| Mouse | look around |
| M | show or hide the map |
| Esc | quit |

The maze is also printed to the console, with `S` at the start and `E` at the exit.

The path to `assets/` is compiled into the program, so it runs from any folder, but the source folder must stay where it was built.

## Architecture

```
src/core/      Maze grid, seeded random numbers, generator (DFS), search (BFS)
src/world/     Camera, Collision, ExitTransition
src/geometry/  Maze → mesh data on the CPU (vertices + indices), basic shapes
src/render/    RAII OpenGL wrappers (Shader, Mesh, Texture), Minimap
src/app/       Window, Input, Config (command line), Application (main loop)
assets/        Shaders and textures
tests/         doctest tests
```

The code is built as two targets:

- **`maze_core`** (static library): `Maze`, `MazeGenerator`, `MazeSearch`, `MazeMeshBuilder`, `Collision`, `ExitTransition` and `Config`. It has no OpenGL and is unit-tested.
- **`maze_explorer`** (the program): everything that needs a window or the GPU, linked against `maze_core`.

- **Logic is separated from rendering.** Everything that doesn't need a GPU is in the `maze_core` library, which doesn't link OpenGL, so including a GL header there fails to build. The tests run in about a second without a window.
- **RAII for every GPU resource.** `Shader`, `Mesh` and `Texture` are move-only: the constructor creates the GL object and the destructor deletes it. `Application` declares the `Window` first, so the OpenGL context exists before any GPU object is created and outlives them all.
- **One maze = one `Level`.** The maze, its exit and all its meshes live in one struct. A new maze is one move assignment, which frees the old GPU buffers automatically.
- **World units are grid squares.** Square `(x, y)` covers `[x, x+1] × [y, y+1]` in world x and z, so turning a position into a square is just `floor`.
- **Outside the grid counts as wall.** Mesh building, collision and search need no special case at the border, and the player can't leave.
- **Errors are exceptions.** Bad command-line input prints the usage before any window opens. Other failures (a missing shader, no OpenGL 3.3) print a message and exit with a non-zero code.

## Design decisions

### Maze generation
The grid has `2n + 1` squares per side: odd squares are rooms, and the squares between them are walls that can be opened. A depth-first search with an explicit stack (no recursion, so 40,000 rooms can't overflow the call stack) visits every room once and opens one wall each time. The result is a **perfect maze**: exactly one path between any two rooms, with the long, winding corridors that DFS is known for.

The random numbers come from `std::mt19937`, whose output the C++ standard fixes exactly, plus my own `below(n)` instead of `std::uniform_int_distribution`, whose output can differ between compilers. That's what makes `--seed` reproduce the same maze everywhere.

The exit is the room farthest from the start by **walking distance**, found with a breadth-first search: BFS visits squares in order of distance, so the last one it reaches is the farthest.

### Wall rendering: one batched mesh, not instancing
All walls form **one mesh drawn with one draw call**. For each wall square, a face is emitted only where it borders a floor square, so faces between two walls (never visible) are never created. Floor and ceiling are one quad each, because a flat surface gains nothing from more triangles.

Instancing a cube per wall square would also be one draw call, but it would draw all six faces of every cube, most of which are hidden inside other walls. Because the maze never changes while you play, building the mesh once on the CPU is simple and draws only faces that can be seen.

### Collision
The player is a circle (radius 0.2) on the ground, tested against the 3×3 squares around it. Movement is resolved **one axis at a time**: if the x step hits a wall it is undone, then the same for z. A blocked axis doesn't affect the other one, so the player slides along walls. Corners are rounded, because the circle is pushed back only as far as it overlaps.

Each frame's time step is capped at 0.05 s, so the longest step is 0.15 squares and the player can't skip over a wall. A `static_assert` fails the build if the speed is raised too far for that.

### Lighting, fog and textures
The light is at the player's eye, like a torch. Each pixel gets Lambert diffuse (`max(dot(N, L), 0)`) with distance falloff, plus a small ambient term. Lighting per pixel rather than per vertex matters here, because the floor is one huge quad whose corners are all far away.

Exponential-squared fog uses the same colour as the background, so far corridors melt away instead of ending at the far plane. Textures repeat once per square (their coordinates are in world units) and use mipmaps, so they don't shimmer in the distance.

### Exit and minimap
Reaching the exit runs a small state machine (playing → fading out → fading in), which lives in `maze_core` and is unit-tested. The maze is swapped on the frame the screen is fully white, so the change is never seen.

The minimap uses an orthographic projection in a corner viewport, drawn with the same flat-colour shader as the fade. Each row's run of wall squares is merged into one quad.

## Tests

```
ctest --test-dir build -C Release --output-on-failure
```

There are 49 test cases covering the maze grid, generation (the maze is perfect, the same seed gives the same maze), BFS search, mesh building (no hidden faces, counter-clockwise winding, UVs), collision (sliding, corners, the maze edge), command-line parsing and the exit transition.

Rendering itself isn't unit-tested, because it needs a GPU. During development, I checked it by rendering frames to images from a test copy of the program.

## Known limitations

- No gamma correction: lighting is computed on sRGB colours as if they were linear.
- No anisotropic filtering, so floor and walls blur at shallow angles in the distance.
- On large mazes a square on the minimap shrinks to about a pixel (100×100 rooms in a 1280×720 window). A map that scrolls with the player would fix this.
- While the window is minimised, the loop keeps running without vsync and uses a full CPU core.

## Credits

Textures are from [ambientCG](https://ambientcg.com) under CC0 (see `assets/textures/CREDITS.txt`).
