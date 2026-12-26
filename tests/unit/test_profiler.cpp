// The profiler costs nothing unless enabled
#include "test.hpp"
#include "profile/Profiler.hpp"

TEST(an_enabled_timer_adds_up_and_a_disabled_one_does_nothing)
{
    unsigned long disabled = 0, enabled = 0;
    {
        profile::ScopedTimer<false> off(disabled, CLOCK_MONOTONIC);
        profile::ScopedTimer<true> on(enabled, CLOCK_MONOTONIC);
        struct timespec pause = { 0, 2000000 };
        nanosleep(&pause, NULL);
    }
    CHECK(disabled == 0);
    CHECK(enabled >= 2000);
}
