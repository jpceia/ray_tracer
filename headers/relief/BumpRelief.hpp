#ifndef BUMPRELIEF_HPP
# define BUMPRELIEF_HPP

# include "relief/Relief.hpp"

// Bump mapping: only the normal follows the heights. Cheap, and the light shows
// the relief, but the image on the surface does not move with the view angle.
class BumpRelief : public Relief
{
public:
    BumpRelief(const Texture& heights, float scale, float depth);

    ReliefPoint apply(const AHittable& object, const vec3f& p,
        const vec3f& normal, const vec3f& view) const;
};

#endif
