#include "test.hpp"

TEST(light_behind_a_surface_adds_nothing)
{
    const std::string scene = "{\"ambient\": {\"ratio\": 0.1, \"color\": \"white\"},"
        "\"cameras\": [{\"position\": [0,1,-10], \"direction\": [0,-0.1,1], \"fov\": 60}],"
        "\"objects\": [{\"type\": \"plane\", \"point\": [0,0,0], \"normal\": [0,1,0], \"material\":"
        "{\"color\": [200,200,200], \"specular\": 1, \"shininess\": 30}}]";
    Scenario* lit = make_scene(scene
        + ", \"lights\": [{\"position\": [0,-1,10], \"intensity\": 1}]}", scenario_args(64, 48));
    Scenario* unlit = make_scene(scene + "}", scenario_args(64, 48));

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
