#include "accel/LinearAccelerator.hpp"

void LinearAccelerator::build(const std::list<AHittable*>& hittables)
{
    _items.clear();
    for (std::list<AHittable*>::const_iterator it = hittables.begin(); it != hittables.end(); ++it)
    {
        Item item;
        item.object = *it;
        item.order = static_cast<int>(_items.size());
        _items.push_back(item);
    }
}

bool LinearAccelerator::closest(const Ray3f& ray, const Range& rng, HitRecord& rec) const
{
    Closest best(rec);

    for (std::size_t i = 0; i < _items.size(); ++i)
        test_closest(_items[i], ray, rng, best);
    return best.found();
}

bool LinearAccelerator::occluded(const Ray3f& ray, const Range& rng, float max_dist) const
{
    for (std::size_t i = 0; i < _items.size(); ++i)
        if (test_occluder(_items[i], ray, rng, max_dist))
            return true;
    return false;
}
