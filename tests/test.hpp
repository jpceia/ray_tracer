// Minimal self-registering test harness (C++98, no dependencies)
#ifndef TEST_HPP
# define TEST_HPP

# include <cmath>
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

// true if the line is accepted by the scene parser
inline bool parses(const std::string& line)
{
    Scenario scenario(scenario_args(8, 8));
    try
    {
        parse_data_item_from_line(scenario, line);
    }
    catch (const std::exception&)
    {
        return false;
    }
    return true;
}

inline Scenario* make_scene(const char* const* lines, std::size_t count, ScenarioArgs args)
{
    Scenario* scenario = new Scenario(args);
    for (std::size_t i = 0; i < count; ++i)
        parse_data_item_from_line(*scenario, lines[i]);
    return scenario;
}

inline std::string temp_path(const char* name)
{
    std::ostringstream path;
    path << "/tmp/rt_test_" << getpid() << "_" << name;
    return path.str();
}

#endif
