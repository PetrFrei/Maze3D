#pragma once

#include "app/Input.h"
#include "app/Window.h"
#include "render/Mesh.h"
#include "render/Minimap.h"
#include "render/Shader.h"
#include "render/Texture.h"
#include "world/Camera.h"
#include "world/ExitTransition.h"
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
        void renderOverlay(float coverage);
        void startNewMaze();

        /// Everything that belongs to one maze. When the player escapes, the whole Level is
        /// replaced with one move assignment, and Mesh's move assignment frees the old buffers.
        struct Level {
            Maze    maze;
            GridPos exit;       // found by searching maze
            Mesh    walls;      // GPU objects built from maze
            Mesh    floor;
            Mesh    ceiling;
            Mesh    exitMarker;
            Minimap minimap;
        };
        static Level buildLevel(const MazeConfig& config);

        // ORDER MATTERS. Members are constructed top to bottom and destroyed
        // bottom to top.
        // Also good to know is that Input keeps a raw pointer into m_window, so
        // a copy or move would leave it pointing at the wrong window. Window deletes
        // these so it deletes them here implicitly.
        Window m_window;
        Input  m_input;     // needs m_window.handle()
        Shader m_shader;    // GPU object: must come after m_window
        Shader m_overlayShader;     // GPU objects too
        Texture m_wallTexture;
        Texture m_floorTexture;
        Texture m_ceilingTexture;
        Mesh   m_screenQuad;        // for the fade overlay
        MazeConfig m_mazeConfig;    // the size of every maze; the seed changes each time
        Level  m_level;     // GPU objects inside: after m_window. Built from m_mazeConfig
        Camera m_camera;    // placed in m_level.maze, so it comes after it
        ExitTransition m_transition;   // plain data: order doesn't matter
        bool m_showMinimap = true;
        bool m_minimapKeyWasDown = false;   // to act on the press of M, not on holding it
    };

} // namespace maze