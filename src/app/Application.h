#pragma once

#include "app/Input.h"
#include "app/Window.h"
#include "render/Mesh.h"
#include "render/Shader.h"
#include "render/Texture.h"
#include "world/Camera.h"
#include "core/Maze.h"
#include "core/MazeGenerator.h"

namespace maze{

    /// Owns everything the game needs and runs the main loop.
    class Application
    {
    public:
        explicit Application(const MazeConfig& mazeConfig);
        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        Application(Application&&) = delete;
        Application& operator=(Application&&) = delete;

        void run();

    private:
        void update(float deltaTime);
        void render(int framebufferWidth, int framebufferHeight);

        // ORDER MATTERS. Members are constructed top to bottom and destroyed
        // bottom to top.
        // Also good to know is that Input keeps a raw pointer into m_window, so
        // a copy or move would leave it pointing at the wrong window. Window deletes
        // these so it deletes them here implicitly.
        Window m_window;
        Input  m_input;     // needs m_window.handle()
        Shader m_shader;    // GPU object: must come after m_window
        Texture m_wallTexture;      // GPU objects too
        Texture m_floorTexture;
        Texture m_ceilingTexture;
        Maze   m_maze;      // plain data, but must come before m_walls (built from it)
        GridPos m_exit;     // found by searching m_maze, so it must come after it
        Mesh   m_walls;     // GPU objects built from m_maze
        Mesh   m_floor;
        Mesh   m_ceiling;
        Camera m_camera;    // plain data: order doesn't matter
    };

} // namespace maze