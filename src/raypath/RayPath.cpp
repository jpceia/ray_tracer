#include "raypath/StraightPath.hpp"

bool RayPath::hides(const Ray3f& ray, float max_dist) const
{
    (void)ray;
    (void)max_dist;
    return false;
}

RayPath::End StraightPath::follow(const Accelerator& scene, Ray3f& ray, const Range& rng,
    HitRecord& rec) const
{
    return scene.closest(ray, rng, rec) ? HIT : ESCAPED;
}
