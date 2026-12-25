#ifndef LINEARACCELERATOR_HPP
# define LINEARACCELERATOR_HPP

# include <vector>
# include "Accelerator.hpp"

// Tests every shape, one after the other. Simple enough to be obviously right:
// the tests use it as the reference for the faster accelerators.
class LinearAccelerator : public Accelerator
{
private:
    std::vector<Item> _items;

public:
    LinearAccelerator() {}
    virtual ~LinearAccelerator() {}

    void build(const std::list<AHittable*>& hittables);
    bool closest(const Ray3f& ray, const Range& rng, HitRecord& rec) const;
    bool occluded(const Ray3f& ray, const Range& rng, float max_dist) const;
};

#endif
