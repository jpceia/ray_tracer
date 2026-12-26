#include <algorithm>
#include "relief/ParallaxRelief.hpp"

static const int LAYERS = 32;
// limits how far the point moves when the surface is seen edge on
static const float MIN_COSINE = 0.1f;

ParallaxRelief::ParallaxRelief(const Texture& heights, float scale, float depth) :
    BumpRelief(heights, scale, depth)
{
}

ReliefPoint ParallaxRelief::apply(const AHittable& object, const vec3f& p,
    const vec3f& normal, const vec3f& view) const
{
    const float towards = rt::dot(view, normal);
    const float cosine = std::max(-towards, MIN_COSINE);
    // movement along the surface for each unit of depth
    const vec3f shift = (view - normal * towards) / cosine;

    // gap: how far the relief still is below the ray, at the current depth
    float z = 0;
    float gap = _depth * (1 - _height(object, p));
    for (int k = 1; gap > 0 && k <= LAYERS; ++k)
    {
        const float next_z = _depth * k / LAYERS;
        const float next_gap = _depth * (1 - _height(object, p + shift * next_z)) - next_z;
        if (next_gap <= 0) // crossed between the two layers
        {
            z += (next_z - z) * gap / (gap - next_gap);
            break;
        }
        z = next_z;
        gap = next_gap;
    }
    return BumpRelief::apply(object, p + shift * z, normal, view);
}
