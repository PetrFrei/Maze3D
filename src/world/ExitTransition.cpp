#include "world/ExitTransition.h"

#include <stdexcept>

namespace maze {

    ExitTransition::ExitTransition(float fadeSeconds)
        : m_fadeSeconds(fadeSeconds)
    {
        if (!(fadeSeconds > 0.0f)) {   // written this way so NaN is refused too
            throw std::invalid_argument("ExitTransition: fadeSeconds must be positive");
        }
    }

    void ExitTransition::start()
    {
        if (m_phase == Phase::Playing) {
            m_phase = Phase::FadingOut;
            m_progress = 0.0f;
        }
    }

    bool ExitTransition::update(float deltaTime)
    {
        if (m_phase == Phase::Playing) {
            return false;
        }

        m_progress += deltaTime / m_fadeSeconds;
        if (m_progress < 1.0f) {
            return false;
        }

        // One fade has finished. Any time left over is dropped: nobody sees a few ms.
        m_progress = 0.0f;
        if (m_phase == Phase::FadingOut) {
            m_phase = Phase::FadingIn;
            return true;               // fully covered: swap the maze now
        }
        m_phase = Phase::Playing;      // fade-in finished
        return false;
    }

    float ExitTransition::coverage() const
    {
        switch (m_phase) {
        case Phase::FadingOut: return m_progress;
        case Phase::FadingIn:  return 1.0f - m_progress;
        case Phase::Playing:   break;
        }
        return 0.0f;
    }

} // namespace maze
