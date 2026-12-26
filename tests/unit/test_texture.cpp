// Images on the surfaces
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>
#include "test.hpp"
#include "texture/ImageTexture.hpp"

// a BMP of thin vertical stripes, one white column in every four
static std::string stripes(int width)
{
    const std::string path = temp_path("stripes.bmp");
    std::vector<vec3f> pixels;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < width; ++j)
            pixels.push_back(vec3f(j % 4 == 1 ? 1.0f : 0.0f));
    std::ofstream file(path.c_str(), std::ios::binary);
    write_bmp(file, width, 4, &pixels[0]);
    return path;
}

static std::string textured_wall(const std::string& file, const char* scale)
{
    return "{\"ambient\": {\"ratio\": 1, \"color\": \"white\"},"
        "\"cameras\": [{\"position\": [0,0,-10], \"direction\": [0,0,1], \"fov\": 60}],"
        "\"objects\": [{\"type\": \"plane\", \"point\": [0,0,0], \"normal\": [0,0,-1],"
        "\"material\": {\"texture\": {\"file\": \"" + file + "\", \"scale\": " + scale + "}}}]}";
}

TEST(images_are_sampled_and_repeated)
{
    const std::string path = stripes(8);
    ImageTexture texture(path);
    CHECK_NEAR(texture.sample(1.5f / 8, 0.5f)[0], 1.0f, 1e-5f);
    CHECK_NEAR(texture.sample(3.5f / 8, 0.5f)[0], 0.0f, 1e-5f);
    CHECK_NEAR(texture.sample(2.0f / 8, 0.5f)[0], 0.5f, 1e-5f);
    CHECK_NEAR(texture.sample(1.5f / 8 - 3, 7.25f)[0], 1.0f, 1e-4f);
    std::remove(path.c_str());
}

TEST(images_are_not_mirrored_on_walls_and_spheres)
{
    PlaneArgs plane;
    plane.point = vec(0, 0, 0);
    plane.normal = vec(0, 0, -1);
    float u0, v0, u1, v1;
    // seen by a camera looking towards +z, the right of the screen is -x
    Plane(plane).surface_uv(vec(0, 0, 0), 1, u0, v0);
    Plane(plane).surface_uv(vec(-0.25f, 0.25f, 0), 1, u1, v1);
    CHECK_NEAR(u1 - u0, 0.25f, 1e-5f);
    CHECK_NEAR(v1 - v0, 0.25f, 1e-5f);

    SphereArgs args;
    args.center = vec(0, 0, 0);
    args.radius = 1;
    Sphere(args).surface_uv(vec(0, 0, -1), 1, u0, v0);
    Sphere(args).surface_uv(vec(-0.6f, 0.0f, -0.8f), 1, u1, v1);
    CHECK_NEAR(u0, 0.5f, 1e-5f);
    CHECK_NEAR(v0, 0.5f, 1e-5f);
    CHECK(u1 > u0);
}

// stripes one pixel wide or so, between the corners of the 4x4 blocks
TEST(block_interpolation_keeps_the_detail_of_textures)
{
    const std::string image = stripes(64);
    const std::string output = temp_path("wall.bmp");
    Scenario* scenario = make_scene(textured_wall(image, "6"), scenario_args(128, 96));
    scenario->draw(output);
    int wrong = 0;
    for (int i = 0; i < 96; ++i)
        for (int j = 0; j < 128; ++j)
            if ((scenario->getPixel(i, j) - scenario->raytrace_pixel(i, j, 1)).lengthSquared() > 0.05f)
                ++wrong;
    CHECK(wrong < 128 * 96 / 100);
    delete scenario;
    std::remove(image.c_str());
    std::remove(output.c_str());
}

TEST(bad_textures_are_reported)
{
    const std::string image = stripes(8);
    const char* const scales[] = { "0", "-1" };
    for (int i = 0; i < 2; ++i)
    {
        bool thrown = false;
        try { delete make_scene(textured_wall(image, scales[i]), scenario_args(8, 8)); }
        catch (const std::exception&) { thrown = true; }
        CHECK(thrown);
    }
    std::string message;
    try { delete make_scene(textured_wall("/missing.png", "1"), scenario_args(8, 8)); }
    catch (const std::exception& e) { message = e.what(); }
    CHECK(message.find("objects[0].material.texture") != std::string::npos);
    std::remove(image.c_str());
}
