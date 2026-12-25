#include <cstdio>
#include <fstream>
#include <vector>
#include "test.hpp"

TEST(small_objects_are_not_lost_between_samples)
{
    std::string path = temp_path("small.bmp");
    {
        Scenario scenario(scenario_args(1080, 720, 2));
        parse_data_item_from_line(scenario, "A 1 0,0,0");
        parse_data_item_from_line(scenario, "C 0,0,-10 0,0,1 60");
        parse_data_item_from_line(scenario, "sp -0.0267,0.0267,0 0.016 255,0,0 0 1");
        parse_data_item_from_line(scenario, "l 0,0,-10 1");
        scenario.draw(path);
    }
    std::ifstream file(path.c_str(), std::ios::binary);
    std::vector<char> data(54 + 1080 * 720 * 3);
    file.read(&data[0], data.size());
    int red = 0;
    for (std::size_t k = 54; k + 2 < data.size(); k += 3)
        if (static_cast<unsigned char>(data[k + 2]) > 50)
            ++red;
    std::remove(path.c_str());
    CHECK(red > 0);
}
