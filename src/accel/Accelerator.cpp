#include "accel/Accelerator.hpp"

void Accelerator::test_closest(const Item& item, const Ray3f& ray, const Range& rng, Closest& best)
{
    HitRecord hit;

    if (!item.object->hit(ray, rng, hit))
        return;
    if (!best.found() || hit.t < best.rec.t || (hit.t == best.rec.t && item.order < best.order))
    {
        best.rec = hit;
        best.rec.hittable = item.object;
        best.order = item.order;
    }
}

bool Accelerator::test_occluder(const Item& item, const Ray3f& ray, const Range& rng, float max_dist)
{
    HitRecord hit;

    return item.object->hit(ray, rng, hit) && hit.t < max_dist;
}
