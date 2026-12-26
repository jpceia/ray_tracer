#ifndef RELIEF_HPP
# define RELIEF_HPP

# include "Vector.hpp"

class AHittable;
class Texture;

// Where the material of a hit is read, and the normal used to light it
struct ReliefPoint
{
    vec3f point;
    vec3f normal;
};

// Relief painted on a surface by a grey height map: white is the surface itself
// and black lies "depth" below it. The shape is not changed, so its outline and
// the shadows it casts stay smooth. Derived classes are the techniques.
class Relief
{
private:
    const Texture& _heights;
    const float _scale;

    // non copyable
    Relief(const Relief& rhs);
    Relief& operator=(const Relief& rhs);

protected:
    const float _depth; // in world units

    // scale is given to AHittable::surface_uv to place the height map
    Relief(const Texture& heights, float scale, float depth);

    // from 0 (bottom) to 1 (top) under the point p of the object
    float _height(const AHittable& object, const vec3f& p) const;
    // the normal of the relief at p, from the slope of the heights around it
    vec3f _tilted_normal(const AHittable& object, const vec3f& p, const vec3f& normal) const;

public:
    virtual ~Relief() {}

    // p is on the object, normal is its unit normal towards the viewer and view
    // the unit direction of the ray
    virtual ReliefPoint apply(const AHittable& object, const vec3f& p,
        const vec3f& normal, const vec3f& view) const = 0;
};

#endif
