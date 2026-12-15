# All third-party dependencies are fetched at configure time, so the project
# builds with nothing but CMake and a C++17 compiler installed.

include(FetchContent)

# Some dependencies declare very old cmake_minimum_required versions, which
# CMake 4.x rejects. This lets them configure without patching them.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# --- GLFW: window, GL context, input ----------------------------------------
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
    URL https://github.com/glfw/glfw/archive/refs/tags/3.4.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SYSTEM)

# --- GLM: math ----------------------------------------------------------------
FetchContent_Declare(glm
    URL https://github.com/g-truc/glm/archive/refs/tags/1.0.1.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SYSTEM)

# --- GLEW: OpenGL function loader (CMake-friendly repackaging with
#     pre-generated sources, so no Python is needed at build time) ------------
set(glew-cmake_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(glew-cmake_BUILD_STATIC ON  CACHE BOOL "" FORCE)
set(ONLY_LIBS               ON  CACHE BOOL "" FORCE)
set(USE_GLU                 OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glew
    URL https://github.com/Perlmint/glew-cmake/archive/refs/tags/glew-cmake-2.2.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SYSTEM)

FetchContent_MakeAvailable(glfw glm glew)

# --- stb_image: JPG/PNG decoding ------------------------------------------------
# stb has no releases and no CMakeLists.txt, so we pin a commit and define the target
# ourselves. It is a separate library so that our warning flags do not apply to it.
FetchContent_Declare(stb
    URL https://github.com/nothings/stb/archive/1da9ade1e66195252114f5da497f244704a6c58d.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(stb)
add_library(stb_image STATIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party/stb_image.cpp)
target_include_directories(stb_image SYSTEM PUBLIC ${stb_SOURCE_DIR})

find_package(OpenGL REQUIRED)

# --- doctest: unit tests --------------------------------------------------------
if(MAZE_BUILD_TESTS)
    set(DOCTEST_NO_INSTALL ON CACHE BOOL "" FORCE)
    FetchContent_Declare(doctest
        URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.11.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SYSTEM)
    FetchContent_MakeAvailable(doctest)
endif()
