#ifndef BOUNDINGBOX_HPP
# define BOUNDINGBOX_HPP

# include <algorithm>
# include "Vector.hpp"
# include "Ray.hpp"

// Axis aligned box, described by its two extreme corners. It is much cheaper to
// test a ray against a box than against a shape, and a ray that misses the box
// cannot hit anything inside it.
struct BoundingBox
{
    vec3f min;
    vec3f max;

    // empty box: extending it with a point gives that point
    BoundingBox() : min(1e30f), max(-1e30f) {}

    void extend(const vec3f& p)
    {
        for (std::size_t i = 0; i < 3; ++i)
        {
            min[i] = std::min(min[i], p[i]);
            max[i] = std::max(max[i], p[i]);
        }
    }

    void extend(const BoundingBox& box)
    {
        extend(box.min);
        extend(box.max);
    }

    // area of the six faces; zero for an empty box
    float area() const
    {
        vec3f d = max - min;
        if (d[0] < 0 || d[1] < 0 || d[2] < 0)
            return 0;
        return 2 * (d[0] * d[1] + d[1] * d[2] + d[2] * d[0]);
    }

    // Grows the box a little, so that rounding never discards a hit on its
    // border (flat shapes have boxes without thickness)
    void pad()
    {
        for (std::size_t i = 0; i < 3; ++i)
        {
            float margin = 1e-4f * (1 + std::max(std::fabs(min[i]), std::fabs(max[i])));
            min[i] -= margin;
            max[i] += margin;
        }
    }

    // Slab test: true if the ray crosses the box for some t in [t_min, t_max].
    // A NaN (ray lying on a face) never makes the box be discarded.
    bool hit(const Ray3f& ray, float t_min, float t_max) const
    {
        const vec3f& origin = ray.getOrigin();
        const vec3f& inverse = ray.getInverseDirection();

        for (std::size_t i = 0; i < 3; ++i)
        {
            float t0 = (min[i] - origin[i]) * inverse[i];
            float t1 = (max[i] - origin[i]) * inverse[i];
            if (inverse[i] < 0)
                std::swap(t0, t1);
            if (t0 > t_min)
                t_min = t0;
            if (t1 * 1.00001f < t_max)
                t_max = t1 * 1.00001f;
            if (t_max < t_min)
                return false;
        }
        return true;
    }
};

#endif
