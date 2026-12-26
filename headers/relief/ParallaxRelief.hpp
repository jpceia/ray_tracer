#ifndef PARALLAXRELIEF_HPP
# define PARALLAXRELIEF_HPP

# include "relief/BumpRelief.hpp"

// Parallax occlusion mapping: the ray is followed below the surface until it
// meets the heights, so that raised parts move in front of hollow ones at
// grazing angles. That point is then lit as in bump mapping.
class ParallaxRelief : public BumpRelief
{
public:
    ParallaxRelief(const Texture& heights, float scale, float depth);

    ReliefPoint apply(const AHittable& object, const vec3f& p,
        const vec3f& normal, const vec3f& view) const;
};

#endif
