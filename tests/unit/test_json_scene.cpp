// The JSON format: strict about its contents
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>
#include "test.hpp"

static void write_file(const std::string& path, const std::string& text)
{
    std::ofstream file(path.c_str());
    file << text;
}

// the error message of loading the text, or "" if it is accepted
static std::string load_error(const std::string& text)
{
    const std::string path = temp_path("scene.json");
    write_file(path, text);
    Scenario scenario(scenario_args(8, 8));
    std::string error;
    try
    {
        update_scenario_from_file(scenario, path);
    }
    catch (const std::exception& e)
    {
        error = e.what();
    }
    std::remove(path.c_str());
    return error;
}

static bool contains(const std::string& text, const char* part)
{
    return text.find(part) != std::string::npos;
}

static std::vector<vec3f> image(const std::string& path)
{
    Scenario scenario(scenario_args(96, 64));
    update_scenario_from_file(scenario, path);
    scenario.prepare();
    std::vector<vec3f> pixels;
    for (int i = 0; i < 64; ++i)
        for (int j = 0; j < 96; ++j)
            pixels.push_back(scenario.raytrace_pixel(i, j));
    return pixels;
}

TEST(every_example_scene_loads)
{
    const char* const names[] = { "columns", "cones", "cube", "gallery", "mirrors", "orrery",
        "test", "showcase", "textures", "relief", "solids", "edge/no_ambient", "edge/no_camera" };

    for (std::size_t n = 0; n < sizeof(names) / sizeof(*names); ++n)
    {
        Scenario scenario(scenario_args(8, 8));
        update_scenario_from_file(scenario, std::string("scenes/") + names[n] + ".json");
        CHECK(!scenario.getHittables().empty());
    }
}

TEST(colours_can_be_written_as_hex_name_or_list)
{
    const char* const colours[] = { "\"#ff0000\"", "\"red\"", "[255, 0, 0]" };
    std::vector<vec3f> first;

    for (std::size_t n = 0; n < 3; ++n)
    {
        const std::string path = temp_path("colour.json");
        write_file(path, std::string("{\"ambient\": {\"ratio\": 1, \"color\": \"white\"},")
            + "\"objects\": [{\"type\": \"sphere\", \"center\": [0,0,5], \"radius\": 2,"
            + "\"material\": {\"color\": " + colours[n] + "}}]}");
        std::vector<vec3f> pixels = image(path);
        std::remove(path.c_str());
        CHECK_NEAR(pixels[32 * 96 + 48][0], 1.0f, 1e-6f);
        CHECK_NEAR(pixels[32 * 96 + 48][1], 0.0f, 1e-6f);
    }
}

TEST(materials_come_from_libraries_and_the_scene_replaces_them)
{
    const std::string library = temp_path("library.json");
    write_file(library, "{\"a\": {\"color\": \"red\"}, \"b\": {\"color\": \"blue\"}}");
    const std::string object = "\"objects\": [{\"type\": \"sphere\", \"center\": [0,0,5],"
        " \"radius\": 2, \"material\": \"a\"}]";
    const std::string head = "{\"ambient\": {\"ratio\": 1, \"color\": \"white\"}, "
        "\"libraries\": [\"" + library + "\"], ";
    const std::string path = temp_path("uses.json");

    write_file(path, head + object + "}");
    CHECK_NEAR(image(path)[32 * 96 + 48][0], 1.0f, 1e-6f);
    write_file(path, head + "\"materials\": {\"a\": {\"color\": \"lime\"}}, " + object + "}");
    CHECK_NEAR(image(path)[32 * 96 + 48][1], 1.0f, 1e-6f);
    std::remove(path.c_str());
    std::remove(library.c_str());
}

TEST(the_example_with_a_library_loads)
{
    Scenario scenario(scenario_args(8, 8));
    update_scenario_from_file(scenario, "scenes/showcase.json");
    CHECK(scenario.getHittables().size() == 6);
    CHECK(scenario.getLights().size() == 2);
}

TEST(invalid_json_scenes_are_rejected_with_their_place)
{
    const std::string sphere = "\"type\": \"sphere\", \"center\": [0,0,5], \"material\": {\"color\": \"red\"}";

    CHECK(load_error("{}") == "");
    CHECK(contains(load_error("{\n\n  nonsense"), "line 3"));
    CHECK(contains(load_error("[]"), "an object was expected"));
    CHECK(contains(load_error("{} {}"), "after the end"));
    CHECK(contains(load_error("{\"object\": []}"), "object: unknown key"));
    CHECK(contains(load_error("{\"objects\": [{" + sphere + "}]}"), "objects[0].radius: missing"));
    CHECK(contains(load_error("{\"objects\": [{" + sphere + ", \"radius\": -1}]}"), "objects[0]: The radius"));
    CHECK(contains(load_error("{\"objects\": [{" + sphere + ", \"radius\": \"1\"}]}"), "objects[0].radius"));
    CHECK(contains(load_error("{\"objects\": [{" + sphere + ", \"radius\": 1, \"x\": 1}]}"), "objects[0].x"));
    CHECK(contains(load_error("{\"objects\": [{" + sphere + ", \"radius\": 1e300}]}"), "objects[0].radius"));
    CHECK(load_error("{\"objects\": [{" + sphere + ", \"radius\": 1e999}]}") != "");
    CHECK(contains(load_error("{\"materials\": {\"m\": {\"color\": \"nope\"}}}"), "materials.m.color"));
    CHECK(contains(load_error("{\"materials\": {\"m\": {\"color\": \"#12345g\"}}}"), "materials.m.color"));
    CHECK(contains(load_error("{\"objects\": [{\"type\": \"sphere\", \"material\": \"none\"}]}"), "unknown material"));
    CHECK(contains(load_error("{\"libraries\": [\"/missing.json\"]}"), "libraries[0]"));
    CHECK(contains(load_error(std::string(100000, '[')), "Too many nested"));
}

TEST(capped_cylinders_and_cones_are_closed_with_disks)
{
    const std::string shape = "\"base\": [0,0,0], \"axis\": [0,2,0], \"radius\": 1, \"height\": 3,"
        " \"material\": {\"color\": \"red\"}";
    Scenario cylinder(scenario_args(8, 8));
    load_scene(cylinder, "{\"objects\": [{\"type\": \"cylinder\", \"capped\": true, " + shape + "}]}");
    CHECK(cylinder.getHittables().size() == 3);
    // a ray going down the axis meets the top, at the height and not at twice it
    HitRecord rec;
    std::list<AHittable*>::const_iterator part = cylinder.getHittables().begin();
    std::advance(part, 2);
    CHECK((*part)->hit(Ray3f(vec(0, 10, 0), vec(0, -1, 0)), Range(1e-4f, 100), rec));
    CHECK_NEAR(rec.p[1], 3.0f, 1e-4f);

    Scenario cone(scenario_args(8, 8));
    load_scene(cone, "{\"objects\": [{\"type\": \"cone\", \"capped\": true, " + shape + "}]}");
    CHECK(cone.getHittables().size() == 2);
    // from below, on the axis, the base cap is met at the base
    CHECK(cone.getHittables().back()->hit(
        Ray3f(vec(0.5f, -10, 0), vec(0, 1, 0)), Range(1e-4f, 100), rec));
    CHECK_NEAR(rec.p[1], 0.0f, 1e-4f);
    Scenario open(scenario_args(8, 8));
    load_scene(open, "{\"objects\": [{\"type\": \"cone\", \"capped\": false, " + shape + "}]}");
    CHECK(open.getHittables().size() == 1);

    CHECK(contains(load_error("{\"objects\": [{\"type\": \"cone\", \"capped\": 1, " + shape + "}]}"),
        "objects[0].capped"));
    CHECK(contains(load_error("{\"objects\": [{\"type\": \"sphere\", \"center\": [0,0,0],"
        " \"radius\": 1, \"capped\": true, \"material\": {\"color\": \"red\"}}]}"),
        "objects[0].capped"));
}

TEST(values_must_make_sense)
{
    const std::string red = "\"material\": {\"color\": \"red\"}";
    const std::string bad[] = {
        "{\"ambient\": {\"ratio\": -1, \"color\": \"white\"}}",
        "{\"lights\": [{\"position\": [0,5,0], \"intensity\": -1}]}",
        "{\"cameras\": [{\"position\": [0,0,0], \"direction\": [0,0,0], \"fov\": 60}]}",
        "{\"cameras\": [{\"position\": [0,0,0], \"direction\": [0,0,1], \"fov\": 0}]}",
        "{\"cameras\": [{\"position\": [0,0,0], \"direction\": [0,0,1], \"fov\": 200}]}",
        "{\"objects\": [{\"type\": \"cylinder\", \"base\": [0,0,0], \"axis\": [0,0,0], \"radius\": 1, \"height\": 1, " + red + "}]}",
        "{\"objects\": [{\"type\": \"cone\", \"base\": [0,0,0], \"axis\": [0,1,0], \"radius\": 1, \"height\": 0, " + red + "}]}",
        "{\"objects\": [{\"type\": \"plane\", \"point\": [0,0,0], \"normal\": [0,0,0], " + red + "}]}",
        "{\"objects\": [{\"type\": \"triangle\", \"vertices\": [[0,0,0],[1,0,0],[2,0,0]], " + red + "}]}",
    };

    for (std::size_t i = 0; i < sizeof(bad) / sizeof(*bad); ++i)
        CHECK(load_error(bad[i]) != "");
}

TEST(camera_names_are_safe_and_unique)
{
    const std::string camera = "\"position\": [0,0,0], \"direction\": [0,0,1], \"fov\": 60}";

    CHECK(load_error("{\"cameras\": [{" + camera + ", {" + camera + "]}") == "");
    CHECK(contains(load_error("{\"cameras\": [{\"name\": \"a/b\", " + camera + "]}"), "cameras[0]"));
    CHECK(contains(load_error("{\"cameras\": [{\"name\": \"a\", " + camera
        + ", {\"name\": \"a\", " + camera + "]}"), "cameras[1]"));
}

TEST(other_formats_are_refused_with_a_hint)
{
    Scenario scenario(scenario_args(8, 8));
    std::string message;
    try
    {
        update_scenario_from_file(scenario, "scenes/legacy/cube.rt");
    }
    catch (const std::exception& e)
    {
        message = e.what();
    }
    CHECK(contains(message, "rt2json.py"));
}
