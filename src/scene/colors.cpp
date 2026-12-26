#include <cctype>
#include <cstdlib>
#include "scene/colors.hpp"

namespace
{

struct NamedColour
{
    const char* name;
    const char* hex;
};

// the CSS values of the basic names
const NamedColour COLOURS[] = {
    {"black", "#000000"}, {"white", "#ffffff"}, {"gray", "#808080"}, {"grey", "#808080"},
    {"silver", "#c0c0c0"}, {"red", "#ff0000"}, {"maroon", "#800000"}, {"orange", "#ffa500"},
    {"yellow", "#ffff00"}, {"olive", "#808000"}, {"lime", "#00ff00"}, {"green", "#008000"},
    {"cyan", "#00ffff"}, {"teal", "#008080"}, {"blue", "#0000ff"}, {"navy", "#000080"},
    {"magenta", "#ff00ff"}, {"purple", "#800080"}, {"pink", "#ffc0cb"}, {"brown", "#a52a2a"},
    {"gold", "#ffd700"}
};

} // namespace

bool parse_colour_text(const std::string& text, vec3f& rgb)
{
    std::string hex = text;

    for (std::size_t i = 0; i < sizeof(COLOURS) / sizeof(*COLOURS); ++i)
        if (text == COLOURS[i].name)
            hex = COLOURS[i].hex;
    if (hex.size() != 7 || hex[0] != '#')
        return false;
    for (std::size_t i = 1; i < 7; ++i)
        if (!std::isxdigit(static_cast<unsigned char>(hex[i])))
            return false;
    for (std::size_t c = 0; c < 3; ++c)
        rgb[c] = static_cast<float>(std::strtol(hex.substr(1 + 2 * c, 2).c_str(), NULL, 16));
    return true;
}
