#pragma once

#include <cstdint>
#include <random>

namespace maze {

    /// A seeded random number generator: the same seed always gives the same sequence.
    class Random {
    public:
        explicit Random(std::uint32_t seed) : m_engine(seed) {}

        /// A number in [0, count). count must be positive.
        ///
        /// Uses % instead of std::uniform_int_distribution on purpose: the standard fixes the
        /// exact output of mt19937, but not of the distributions, so with those the same seed
        /// could give a different maze on another compiler.
        int below(int count)
        {
            const auto value = static_cast<std::uint32_t>(m_engine());
            return static_cast<int>(value % static_cast<std::uint32_t>(count));
        }

    private:
        std::mt19937 m_engine;
    };

    /// A different seed on every call, taken from the operating system.
    inline std::uint32_t randomSeed()
    {
        return static_cast<std::uint32_t>(std::random_device{}());
    }

} // namespace maze
