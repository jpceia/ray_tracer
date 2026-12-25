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
    s << x << "," << y << "," << z;
    return s.str();
}

static void add_random_shapes(Scenario& scenario, int count)
{
    unsigned int state = 7;

    for (int i = 0; i < count; ++i)
    {
        std::ostringstream line;
        std::string a = point(state);
        std::string b = point(state);
        std::string c = point(state);
        float r = next(state, 0.1f, 0.9f);
        switch (i % 6)
        {
            case 0: line << "sp " << a << " " << r; break;
            case 1: line << "cy " << a << " " << b << " " << r << " 2"; break;
            case 2: line << "co " << a << " " << b << " " << r << " 2"; break;
            case 3: line << "di " << a << " " << b << " " << r; break;
            case 4: line << "tr " << a << " " << b << " " << c; break;
            default: line << "pa " << a << " " << b << " " << c; break;
        }
        line << " " << (i * 37) % 256 << "," << (i * 91) % 256 << ",200 0.4 0.8 0.5 20 0.4";
        parse_data_item_from_line(scenario, line.str());
    }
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
    parse_data_item_from_line(scenario, "A 0.3 255,255,255");
    parse_data_item_from_line(scenario, "C 0,0,-20 0,0,1 70");
    parse_data_item_from_line(scenario, "l 5,8,-10 0.6");
    parse_data_item_from_line(scenario, "pl 0,-7,0 0,1,0 90,90,90 0.5 1 0 0 0.5");
    add_random_shapes(scenario, 300);
    CHECK(differences(scenario, 96, 72) == 0);
}

TEST(overlapping_shapes_keep_the_order_of_the_list)
{
    Scenario scenario(scenario_args(32, 24));
    parse_data_item_from_line(scenario, "A 1 0,0,0");
    parse_data_item_from_line(scenario, "C 0,0,-5 0,0,1 70");
    for (int i = 0; i < 9; ++i)
    {
        std::ostringstream line;
        line << "di 0,0,0 0,0,-1 2 " << 20 * i + 40 << ",0,0";
        parse_data_item_from_line(scenario, line.str());
    }
    CHECK(differences(scenario, 32, 24) == 0);
}

TEST(hierarchy_of_an_empty_scene)
{
    Scenario scenario(scenario_args(16, 12));
    parse_data_item_from_line(scenario, "A 0.5 255,255,255");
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
    parse_data_item_from_line(scenario, "sp 0,0,0 1 255,0,0");
    scenario.prepare();
    scenario.prepare();
    CHECK(builds == 1);
    parse_data_item_from_line(scenario, "sp 2,0,0 1 0,255,0");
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
