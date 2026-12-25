#include "hittable/BoundedHittable.hpp"

static BoundingBox padded(BoundingBox box)
{
    box.pad();
    return box;
}

BoundedHittable::BoundedHittable(const std::string& name, const Material& material, const BoundingBox& box) :
    AHittable(name, material),
    _box(padded(box))
{
}

BoundedHittable::BoundedHittable(const BoundedHittable& rhs) :
    AHittable(rhs),
    _box(rhs._box)
{
}

const BoundingBox* BoundedHittable::bounds() const
{
    return &_box;
}

bool BoundedHittable::hit(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const
{
    if (!_box.hit(ray, t_rng.min, t_rng.max))
        return false;
    return _hit_shape(ray, t_rng, rec);
}
