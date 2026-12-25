#include <cstdio>
#include <fstream>
#include "test.hpp"

TEST(values_must_make_sense)
{
    CHECK(!parses("l 0,5,0 -1 255,255,255"));
    CHECK(!parses("sp 0,0,0 -1 255,0,0"));
    CHECK(!parses("cy 0,0,0 0,0,0 1 1 255,0,0"));
    CHECK(!parses("co 0,0,0 0,1,0 1 0 255,0,0"));
    CHECK(!parses("pl 0,0,0 0,0,0 255,0,0"));
    CHECK(!parses("tr 0,0,0 1,0,0 2,0,0 255,0,0"));
    CHECK(!parses("C 0,0,0 0,0,0 60"));
    CHECK(!parses("C 0,0,0 0,0,1 0"));
    CHECK(!parses("C 0,0,0 0,0,1 200"));
    CHECK(!parses("A -1 255,255,255"));
}

TEST(errors_report_the_line_number)
{
    std::string path = temp_path("bad.rt");
    {
        std::ofstream file(path.c_str());
        file << "A 0.2 255,255,255\n\nsp 0,0,0\n";
    }
    Scenario scenario(scenario_args(8, 8));
    std::string message;
    try
    {
        update_scenario_from_file(scenario, path);
    }
    catch (const std::exception& e)
    {
        message = e.what();
    }
    std::remove(path.c_str());
    CHECK(message.find("line 3") != std::string::npos);
}
