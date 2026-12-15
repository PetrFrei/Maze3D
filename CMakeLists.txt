cmake_minimum_required(VERSION 3.25)

project(MazeExplorer
    VERSION 0.1.0
    DESCRIPTION "Procedural first-person maze explorer"
    LANGUAGES C CXX)

# --- Language settings --------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MAZE_BUILD_TESTS "Build unit tests" ON)

# --- Helpers ------------------------------------------------------------------
include(cmake/Dependencies.cmake)
include(cmake/CompilerWarnings.cmake)

add_library(maze_core STATIC
      src/app/Config.cpp
      src/core/Maze.cpp
      src/core/MazeGenerator.cpp
      src/core/MazeSearch.cpp
      src/geometry/MazeMeshBuilder.cpp
      src/world/Collision.cpp
      src/world/ExitTransition.cpp)
target_include_directories(maze_core PUBLIC src)
target_link_libraries(
    maze_core 
    PRIVATE maze_warnings
    PUBLIC  glm::glm)

# --- Application ----------------------------------------------------------------
add_executable(maze_explorer
    src/main.cpp
    src/app/Window.cpp
    src/render/Shader.cpp
    src/render/Mesh.cpp
    src/render/Texture.cpp
    src/render/Minimap.cpp
    src/world/Camera.cpp
    src/geometry/Primitives.cpp
    src/app/Input.cpp
    src/app/Application.cpp)
target_include_directories(maze_explorer PRIVATE src)
target_link_libraries(maze_explorer PRIVATE
    maze_core
    maze_warnings
    glfw
    libglew_static
    stb_image
    glm::glm
    OpenGL::GL)
target_compile_definitions(maze_explorer PRIVATE
    GLFW_INCLUDE_NONE
    GLEW_STATIC
    MAZE_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT maze_explorer)

 # --- Tests ----------------------------------------------------------------------
 if(MAZE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
 endif()
