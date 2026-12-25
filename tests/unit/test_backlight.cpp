#include "test.hpp"

TEST(light_behind_a_surface_adds_nothing)
{
    const char* const lines[] = {
        "A 0.1 255,255,255",
        "C 0,1,-10 0,-0.1,1 60",
        "pl 0,0,0 0,1,0 200,200,200 1 1 1 30",
        "l 0,-1,10 1",
    };
    Scenario* lit = make_scene(lines, 4, scenario_args(64, 48));
    Scenario* unlit = make_scene(lines, 3, scenario_args(64, 48));

    lit->prepare();
    unlit->prepare();
    for (int i = 0; i < 48; ++i)
        for (int j = 0; j < 64; ++j)
        {
            vec3f a = lit->raytrace_pixel(i, j);
            vec3f b = unlit->raytrace_pixel(i, j);
            CHECK_NEAR((a - b).length(), 0.0f, 1e-6f);
            if ((a - b).length() > 1e-6f)
                i = j = 1000; // report only once
        }
    delete lit;
    delete unlit;
}
