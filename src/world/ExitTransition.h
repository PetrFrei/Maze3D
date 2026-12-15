#pragma once

namespace maze {

    /// What happens after the player reaches the exit: the screen fades out, the maze is
    /// replaced while it is fully covered, and the screen fades back in.
    ///
    ///   Playing --start()--> FadingOut --(covered: update() returns true)--> FadingIn --> Playing
    ///
    /// Pure logic with no OpenGL, so it is unit-tested. The Application draws coverage()
    /// as a full-screen overlay and builds the new maze when update() says so.
    class ExitTransition
    {
    public:
        /// fadeSeconds is the length of each half (out, then in). Must be positive.
        explicit ExitTransition(float fadeSeconds);

        /// Starts fading out. Ignored unless playing, so standing on the exit for several
        /// frames starts it only once.
        void start();

        /// Advances the fade. Returns true exactly once per start(): on the frame the screen
        /// becomes fully covered, which is when to swap in the new maze.
        [[nodiscard]] bool update(float deltaTime);

        /// How much of the screen the overlay hides: 0 = none, 1 = all of it.
        [[nodiscard]] float coverage() const;

        [[nodiscard]] bool isPlaying() const { return m_phase == Phase::Playing; }

    private:
        enum class Phase { Playing, FadingOut, FadingIn };

        float m_fadeSeconds;
        Phase m_phase = Phase::Playing;
        float m_progress = 0.0f;   // 0..1 through the current fade
    };

} // namespace maze
