#include <cmath>
#include "relief/Relief.hpp"
#include "hittable/AHittable.hpp"
#include "texture/Texture.hpp"

// distance, in world units, between the samples that measure the slope
static const float STEP = 0.01f;

Relief::Relief(const Texture& heights, float scale, float depth) :
    _heights(heights), _scale(scale), _depth(depth)
{
}

float Relief::_height(const AHittable& object, const vec3f& p) const
{
    float u, v;

    object.surface_uv(p, _scale, u, v);
    const vec3f grey = _heights.sample(u, v);
    return (grey[0] + grey[1] + grey[2]) / 3;
}

vec3f Relief::_tilted_normal(const AHittable& object, const vec3f& p, const vec3f& normal) const
{
    // two directions along the surface, from any axis not parallel to the normal
    vec3f axis;
    axis[std::fabs(normal[0]) < 0.9f ? 0 : 1] = 1;
    const vec3f a = rt::cross(axis, normal).normalize();
    const vec3f b = rt::cross(normal, a);

    const float slope_a = (_height(object, p + a * STEP) - _height(object, p - a * STEP))
        / (2 * STEP);
    const float slope_b = (_height(object, p + b * STEP) - _height(object, p - b * STEP))
        / (2 * STEP);
    return (normal - (a * slope_a + b * slope_b) * _depth).normalize();
}
