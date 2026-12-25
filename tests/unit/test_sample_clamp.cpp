#include "test.hpp"

TEST(samples_are_clamped_before_being_averaged)
{
    const char* const lines[] = {
        "A 0 0,0,0",
        "C 0,0,-10 0,0,1 60",
        "sp 0,0,0 2 255,255,255 0 1",
        "l 0,0,-10 20",
    };
    Scenario* scenario = make_scene(lines, 4, scenario_args(64, 48, 8));
    float max = 0;

    scenario->prepare();
    for (int j = 0; j < 64; ++j)
        max = std::max(max, scenario->raytrace_pixel(24, j, 8)[0]);
    CHECK(max <= 1.0001f);
    delete scenario;
}
