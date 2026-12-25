#ifndef COLORS_HPP
# define COLORS_HPP

# include <string>
# include "Vector.hpp"

// "#rrggbb" or a basic colour name, as components from 0 to 255.
// Returns false if the text is neither.
bool parse_colour_text(const std::string& text, vec3f& rgb);

#endif
