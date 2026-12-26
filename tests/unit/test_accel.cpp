// Every accelerator must give exactly the same image as testing every shape
#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include "test.hpp"
#include "accel/MedianAccelerator.hpp"
#include "accel/LinearAccelerator.hpp"
#include "accel/SAHAccelerator.hpp"

static float next(unsigned int& state, float min, float max)
{
    state = state * 1103515245u + 12345u;
    return min + (max - min) * ((state >> 8) % 10000) / 10000.0f;
}

static std::string point(unsigned int& state)
{
    std::ostringstream s;
    float x = next(state, -8, 8);
    float y = next(state, -6, 6);
    float z = next(state, -4, 12);
    s << "[" << x << "," << y << "," << z << "]";
    return s.str();
}

static std::string sphere(const std::string& center, const char* colour)
{
    return "{\"type\": \"sphere\", \"center\": " + center + ", \"radius\": 1, "
        "\"material\": {\"color\": \"" + colour + "\"}}";
}

static std::string random_shapes(int count)
{
    unsigned int state = 7;
    std::ostringstream out;

    for (int i = 0; i < count; ++i)
    {
        std::string a = point(state);
        std::string b = point(state);
        std::string c = point(state);
        float r = next(state, 0.1f, 0.9f);
        out << ",{\"material\": {\"color\": [" << (i * 37) % 256 << "," << (i * 91) % 256
            << ",200], \"ambient\": 0.4, \"diffusion\": 0.8, \"specular\": 0.5, "
            "\"shininess\": 20, \"mirror\": 0.4}, \"type\": ";
        switch (i % 6)
        {
            case 0:
                out << "\"sphere\", \"center\": " << a << ", \"radius\": " << r;
                break;
            case 1:
            case 2:
                out << (i % 6 == 1 ? "\"cylinder\"" : "\"cone\"") << ", \"base\": " << a
                    << ", \"axis\": " << b << ", \"radius\": " << r << ", \"height\": 2";
                break;
            case 3:
                out << "\"disk\", \"center\": " << a << ", \"normal\": " << b << ", \"radius\": " << r;
                break;
            default:
                out << (i % 6 == 4 ? "\"triangle\"" : "\"parallelogram\"")
                    << ", \"vertices\": [" << a << "," << b << "," << c << "]";
        }
        out << "}";
    }
    return out.str();
}

static std::vector<vec3f> trace(Scenario& scenario, Accelerator* accelerator, int width, int height)
{
    scenario.setAccelerator(accelerator);
    scenario.prepare();
    std::vector<vec3f> image;
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            image.push_back(scenario.raytrace_pixel(i, j));
    return image;
}

static int count_differences(const std::vector<vec3f>& a, const std::vector<vec3f>& b)
{
    int count = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        if ((a[i] - b[i]).lengthSquared() != 0)
            ++count;
    return count;
}

// pixels where any of the hierarchies disagrees with the linear search
static int differences(Scenario& scenario, int width, int height)
{
    std::vector<vec3f> linear = trace(scenario, new LinearAccelerator(), width, height);
    return count_differences(linear, trace(scenario, new MedianAccelerator(), width, height))
        + count_differences(linear, trace(scenario, new SAHAccelerator(), width, height));
}

TEST(hierarchy_matches_the_linear_search)
{
    Scenario scenario(scenario_args(96, 72));
    load_scene(scenario, "{\"ambient\": {\"ratio\": 0.3, \"color\": \"white\"},"
        "\"cameras\": [{\"position\": [0,0,-20], \"direction\": [0,0,1], \"fov\": 70}],"
        "\"lights\": [{\"position\": [5,8,-10], \"intensity\": 0.6}],"
        "\"objects\": [{\"type\": \"plane\", \"point\": [0,-7,0], \"normal\": [0,1,0], \"material\":"
        "{\"color\": [90,90,90], \"ambient\": 0.5, \"mirror\": 0.5}}" + random_shapes(300) + "]}");
    CHECK(differences(scenario, 96, 72) == 0);
}

TEST(overlapping_shapes_keep_the_order_of_the_list)
{
    Scenario scenario(scenario_args(32, 24));
    std::ostringstream objects;
    for (int i = 0; i < 9; ++i)
        objects << (i ? "," : "") << "{\"type\": \"disk\", \"center\": [0,0,0], \"normal\": [0,0,-1], "
            "\"radius\": 2, \"material\": {\"color\": [" << 20 * i + 40 << ",0,0]}}";
    load_scene(scenario, "{\"ambient\": {\"ratio\": 1, \"color\": \"black\"},"
        "\"cameras\": [{\"position\": [0,0,-5], \"direction\": [0,0,1], \"fov\": 70}],"
        "\"objects\": [" + objects.str() + "]}");
    CHECK(differences(scenario, 32, 24) == 0);
}

TEST(hierarchy_of_an_empty_scene)
{
    Scenario scenario(scenario_args(16, 12));
    load_scene(scenario, "{\"ambient\": {\"ratio\": 0.5, \"color\": \"white\"}}");
    CHECK(differences(scenario, 16, 12) == 0);
}

TEST(tracing_an_unprepared_scene_is_an_error)
{
    Scenario scenario(scenario_args(16, 12));
    bool thrown = false;
    try
    {
        scenario.raytrace_pixel(0, 0);
    }
    catch (const std::logic_error&)
    {
        thrown = true;
    }
    CHECK(thrown);
}

namespace
{

struct CountingAccelerator : public LinearAccelerator
{
    int& builds;

    CountingAccelerator(int& builds) : builds(builds) {}

    void build(const std::list<AHittable*>& hittables)
    {
        ++builds;
        LinearAccelerator::build(hittables);
    }
};

} // namespace

TEST(the_accelerator_is_built_only_when_the_shapes_change)
{
    Scenario scenario(scenario_args(16, 12));
    int builds = 0;

    scenario.setAccelerator(new CountingAccelerator(builds));
    load_scene(scenario, "{\"objects\": [" + sphere("[0,0,0]", "red") + "]}");
    scenario.prepare();
    scenario.prepare();
    CHECK(builds == 1);
    load_scene(scenario, "{\"objects\": [" + sphere("[2,0,0]", "lime") + "]}");
    scenario.prepare();
    CHECK(builds == 2);
}

// spheres ever further apart: each best cut separates only the last ones
TEST(uneven_scenes_do_not_make_the_tree_too_deep)
{
    std::list<AHittable*> shapes;
    float x = 1;
    for (int i = 0; i < 300; ++i)
    {
        SphereArgs args;
        args.center = vec(x, 0, 0);
        args.radius = x * 0.01f;
        shapes.push_back(new Sphere(args));
        x *= 1.1f;
    }
    SAHAccelerator sah;
    sah.build(shapes);
    CHECK(sah.depth() > 8);
    CHECK(sah.depth() < 63);
    for (std::list<AHittable*>::iterator it = shapes.begin(); it != shapes.end(); ++it)
        delete *it;
}
