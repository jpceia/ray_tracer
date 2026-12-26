// Bump and parallax mapping
#include <cstdio>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <vector>
#include "test.hpp"
#include "relief/create_relief.hpp"
#include "texture/ImageTexture.hpp"

static const int SIZE = 64;

// a BMP of one grey, or of a ramp growing from left to right
static std::string heights(const char* name, float grey, bool ramp)
{
    const std::string path = temp_path(name);
    std::vector<vec3f> pixels;
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            pixels.push_back(vec3f(ramp ? j / (SIZE - 1.0f) : grey));
    std::ofstream file(path.c_str(), std::ios::binary);
    write_bmp(file, SIZE, SIZE, &pixels[0]);
    return path;
}

static Plane wall()
{
    PlaneArgs args;
    args.point = vec(0, 0, 0);
    args.normal = vec(0, 0, -1);
    return Plane(args);
}

static ReliefPoint apply(const char* technique, const std::string& path, float depth)
{
    const ImageTexture image(path);
    const std::auto_ptr<Relief> relief(create_relief(technique, image, 1, depth));
    const Plane plane = wall();
    return relief->apply(plane, vec(0, 0, 0), vec(0, 0, -1), vec(0.6f, 0, 0.8f));
}

TEST(flat_heights_leave_the_surface_as_it_is)
{
    const std::string path = heights("white.bmp", 1, false);
    const char* const techniques[] = { "bump", "parallax" };
    for (int i = 0; i < 2; ++i)
    {
        const ReliefPoint result = apply(techniques[i], path, 0.2f);
        CHECK_NEAR(result.point.lengthSquared(), 0.0f, 1e-6f);
        CHECK_NEAR(result.normal[2], -1.0f, 1e-5f);
    }
    std::remove(path.c_str());
}

TEST(normals_lean_away_from_the_rising_side)
{
    const std::string path = heights("ramp.bmp", 0, true);
    // the image grows towards -x on this wall, so the normal leans to +x
    const ReliefPoint result = apply("bump", path, 0.5f);
    CHECK(result.normal[0] > 0.1f);
    CHECK_NEAR(result.normal[1], 0.0f, 1e-3f);
    CHECK(result.normal[2] < 0);
    std::remove(path.c_str());
}

TEST(only_parallax_moves_the_point_along_the_view)
{
    const std::string path = heights("black.bmp", 0, false);
    // the ray reaches the bottom 0.2 below, having moved 0.2 * 0.6 / 0.8
    const ReliefPoint moved = apply("parallax", path, 0.2f);
    CHECK_NEAR(moved.point[0], 0.15f, 1e-4f);
    CHECK_NEAR(moved.point[2], 0.0f, 1e-6f);
    CHECK_NEAR(apply("bump", path, 0.2f).point[0], 0.0f, 1e-6f);
    std::remove(path.c_str());
}

static std::string relief_wall(const std::string& file, const char* extra)
{
    return "{\"ambient\": {\"ratio\": 0.2, \"color\": \"white\"},"
        "\"cameras\": [{\"position\": [0,0,-10], \"direction\": [0,0,1], \"fov\": 60}],"
        "\"lights\": [{\"position\": [-8,0,-2], \"intensity\": 1}],"
        "\"objects\": [{\"type\": \"plane\", \"point\": [0,0,0], \"normal\": [0,0,-1],"
        "\"material\": {\"color\": \"white\", \"relief\": {\"file\": \"" + file + "\"" + extra + "}}}]}";
}

static vec3f centre_of(const std::string& json, const std::string& override_)
{
    ScenarioArgs args = scenario_args(32, 32);
    args.relief = override_;
    const std::auto_ptr<Scenario> scenario(make_scene(json, args));
    scenario->prepare();
    return scenario->raytrace_pixel(16, 16, 1);
}

TEST(the_argument_replaces_the_technique_of_the_scene)
{
    const std::string path = heights("ramp2.bmp", 0, true);
    const std::string json = relief_wall(path, ", \"depth\": 0.5");
    CHECK((centre_of(json, "") - centre_of(json, "off")).lengthSquared() > 1e-4f);
    CHECK_NEAR((centre_of(json, "") - centre_of(json, "bump")).lengthSquared(), 0.0f, 1e-10f);
    std::remove(path.c_str());
}

// relief without a colour image must not be interpolated between block corners
TEST(block_interpolation_keeps_the_detail_of_relief)
{
    const std::string path = heights("ramp3.bmp", 0, true);
    const std::string output = temp_path("relief.bmp");
    const std::auto_ptr<Scenario> scenario(make_scene(
        relief_wall(path, ", \"depth\": 0.5, \"scale\": 0.7"), scenario_args(96, 64)));
    scenario->draw(output);
    int wrong = 0;
    for (int i = 0; i < 64; ++i)
        for (int j = 0; j < 96; ++j)
            if ((scenario->getPixel(i, j) - scenario->raytrace_pixel(i, j, 1)).lengthSquared() > 0.01f)
                ++wrong;
    CHECK(wrong < 96 * 64 / 100);
    std::remove(path.c_str());
    std::remove(output.c_str());
}

TEST(bad_relief_is_reported)
{
    const std::string path = heights("white2.bmp", 1, false);
    const char* const bad[] = { ", \"technique\": \"other\"", ", \"depth\": 0", ", \"scale\": -1" };
    for (int i = 0; i < 3; ++i)
    {
        std::string message;
        try { delete make_scene(relief_wall(path, bad[i]), scenario_args(8, 8)); }
        catch (const std::exception& e) { message = e.what(); }
        CHECK(message.find("objects[0].material.relief") != std::string::npos);
    }
    std::remove(path.c_str());
}
