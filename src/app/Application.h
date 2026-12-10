#pragma once

#include "app/Input.h"
#include "app/Window.h"
#include "render/Mesh.h"
#include "render/Shader.h"
#include "world/Camera.h"

namespace maze{

    /// Owns everything the game needs and runs the main loop.
    class Application
    {
    public:
        Application();

        // Input keeps a raw pointer into m_window, so a copy or move would leave
        // it pointing at the wrong window. Window already deletes these, which
        // deletes them here implicitly. Saying it out loud documents the intent.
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
        Mesh   m_cube;      // GPU object: must come after m_window
        Camera m_camera;    // plain data: order doesn't matter
    };

} // namespace maze