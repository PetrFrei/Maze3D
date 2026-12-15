#include "world/ExitTransition.h"

#include <doctest/doctest.h>

#include <stdexcept>

using namespace maze;
using doctest::Approx;

TEST_CASE("ExitTransition starts in play with nothing covered")
{
    ExitTransition t(1.0f);
    CHECK(t.isPlaying());
    CHECK(t.coverage() == 0.0f);
    CHECK_FALSE(t.update(10.0f));   // time passing while playing changes nothing
    CHECK(t.isPlaying());
}

TEST_CASE("ExitTransition fades out, asks for a new maze once, then fades in")
{
    ExitTransition t(1.0f);
    t.start();
    CHECK_FALSE(t.isPlaying());

    CHECK_FALSE(t.update(0.25f));
    CHECK(t.coverage() == Approx(0.25f));
    CHECK_FALSE(t.update(0.5f));
    CHECK(t.coverage() == Approx(0.75f));

    CHECK(t.update(0.25f));                 // reaches 1: swap the maze now
    CHECK(t.coverage() == Approx(1.0f));    // and the swap happens behind a full overlay

    CHECK_FALSE(t.update(0.5f));            // fading in never asks again
    CHECK(t.coverage() == Approx(0.5f));
    CHECK_FALSE(t.update(0.5f));
    CHECK(t.isPlaying());
    CHECK(t.coverage() == 0.0f);
}

TEST_CASE("ExitTransition ignores start() while it is already running")
{
    ExitTransition t(1.0f);
    t.start();
    CHECK_FALSE(t.update(0.5f));
    t.start();                              // still on the exit square next frame
    CHECK(t.coverage() == Approx(0.5f));    // not restarted

    CHECK(t.update(0.5f));
    t.start();                              // the new maze is fading in
    CHECK(t.coverage() == Approx(1.0f));
}

TEST_CASE("ExitTransition: one long frame ends a fade but never skips the swap")
{
    ExitTransition t(0.5f);
    t.start();
    CHECK(t.update(3.0f));                  // far past the end of the fade-out
    CHECK(t.coverage() == Approx(1.0f));    // but the fade-in is not skipped with it
    CHECK_FALSE(t.update(3.0f));
    CHECK(t.isPlaying());
}

TEST_CASE("ExitTransition refuses a fade that takes no time")
{
    CHECK_THROWS_AS(ExitTransition(0.0f), std::invalid_argument);
    CHECK_THROWS_AS(ExitTransition(-1.0f), std::invalid_argument);
}
