#include "test.hpp"

TEST(samples_are_clamped_before_being_averaged)
{
    Scenario* scenario = make_scene("{\"ambient\": {\"ratio\": 0, \"color\": \"black\"},"
        "\"cameras\": [{\"position\": [0,0,-10], \"direction\": [0,0,1], \"fov\": 60}],"
        "\"lights\": [{\"position\": [0,0,-10], \"intensity\": 20}],"
        "\"objects\": [{\"type\": \"sphere\", \"center\": [0,0,0], \"radius\": 2, \"material\":"
        "{\"color\": \"white\", \"ambient\": 0, \"diffusion\": 1}}]}", scenario_args(64, 48, 8));
    float max = 0;

    scenario->prepare();
    for (int j = 0; j < 64; ++j)
        max = std::max(max, scenario->raytrace_pixel(24, j, 8)[0]);
    CHECK(max <= 1.0001f);
    delete scenario;
}
