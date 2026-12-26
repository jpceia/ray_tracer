#include "relief/create_relief.hpp"
#include "relief/BumpRelief.hpp"
#include "relief/ParallaxRelief.hpp"

bool is_relief(const std::string& technique)
{
    return technique == "bump" || technique == "parallax";
}

Relief* create_relief(const std::string& technique, const Texture& heights,
    float scale, float depth)
{
    if (technique == "bump")
        return new BumpRelief(heights, scale, depth);
    if (technique == "parallax")
        return new ParallaxRelief(heights, scale, depth);
    return NULL;
}
