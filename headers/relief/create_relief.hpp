#ifndef CREATE_RELIEF_HPP
# define CREATE_RELIEF_HPP

# include <string>
# include "relief/Relief.hpp"

// for messages; "off" is accepted where the technique of a scene is replaced
# define RELIEF_NAMES "bump|parallax"

bool is_relief(const std::string& technique);

// the caller owns the result; NULL if the technique is unknown
Relief* create_relief(const std::string& technique, const Texture& heights,
    float scale, float depth);

#endif
