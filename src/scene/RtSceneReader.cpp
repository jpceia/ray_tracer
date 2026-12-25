#include <fstream>
#include <sstream>
#include <stdexcept>
#include "scene/RtSceneReader.hpp"
#include "miniRT.hpp"

void RtSceneReader::read(Scenario& scenario, const std::string& fname) const
{
    std::ifstream file(fname.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error opening file");
    std::string line;
    for (int number = 1; std::getline(file, line); ++number)
    {
        try
        {
            parse_data_item_from_line(scenario, line);
        }
        catch (const std::exception& e)
        {
            std::stringstream message;
            message << fname << ", line " << number << ": " << e.what();
            throw std::runtime_error(message.str());
        }
    }
}
