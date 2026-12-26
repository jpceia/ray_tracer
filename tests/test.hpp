// Minimal self-registering test harness (C++98, no dependencies)
#ifndef TEST_HPP
# define TEST_HPP

# include <cmath>
# include <cstdio>
# include <fstream>
# include <sstream>
# include <iostream>
# include <string>
# include <unistd.h>
# include "miniRT.hpp"

struct TestCase
{
    const char* name;
    void (*run)();
    TestCase* next;

    TestCase(const char* name, void (*run)());
};

void test_failure(const char* file, int line, const std::string& what);

# define TEST(name) \
    static void name(); \
    static TestCase name##_case(#name, name); \
    static void name()

# define CHECK(cond) \
    do { if (!(cond)) test_failure(__FILE__, __LINE__, #cond); } while (0)

# define CHECK_NEAR(a, b, eps) \
    do { if (!(std::fabs((a) - (b)) <= (eps))) \
        test_failure(__FILE__, __LINE__, #a " != " #b); } while (0)

// ------------------------------------------------------------------ helpers

inline vec3f vec(float x, float y, float z)
{
    vec3f v;
    v[0] = x;
    v[1] = y;
    v[2] = z;
    return v;
}

inline ScenarioArgs scenario_args(int width, int height, int antialias = 1)
{
    ScenarioArgs args;
    args.width = width;
    args.height = height;
    args.n_reflections = 3;
    args.n_antialias = antialias;
    args.n_threads = 4;
    return args;
}

// adds the items of a JSON scene to the scenario, through a temporary file
inline void load_scene(Scenario& scenario, const std::string& json)
{
    std::ostringstream path;
    path << "/tmp/rt_test_" << getpid() << "_scene.json";
    {
        std::ofstream file(path.str().c_str());
        file << json;
    }
    update_scenario_from_file(scenario, path.str());
    std::remove(path.str().c_str());
}

inline Scenario* make_scene(const std::string& json, ScenarioArgs args)
{
    Scenario* scenario = new Scenario(args);
    try
    {
        load_scene(*scenario, json);
    }
    catch (...)
    {
        delete scenario;
        throw;
    }
    return scenario;
}

inline std::string temp_path(const char* name)
{
    std::ostringstream path;
    path << "/tmp/rt_test_" << getpid() << "_" << name;
    return path.str();
}

#endif
