#include "relief/BumpRelief.hpp"

BumpRelief::BumpRelief(const Texture& heights, float scale, float depth) :
    Relief(heights, scale, depth)
{
}

ReliefPoint BumpRelief::apply(const AHittable& object, const vec3f& p,
    const vec3f& normal, const vec3f& view) const
{
    (void)view;
    ReliefPoint result;

    result.point = p;
    result.normal = _tilted_normal(object, p, normal);
    return result;
}
