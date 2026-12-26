#ifndef SCHWARZSCHILDPATH_HPP
# define SCHWARZSCHILDPATH_HPP

# include "raypath/RayPath.hpp"

// Light around a black hole that does not rotate. radius is the one of the
// event horizon. The path of light obeys, in its plane,
//
//     u'' + u = 3/2 radius u^2        with u = 1 / r
//
// which in space is the motion under the acceleration
//
//     a = -3/2 radius h^2 x / |x|^5   with h = |x cross v|, constant on a ray
//
// It is integrated in steps that grow with the distance, and each step is
// tested against the scene as a straight segment.
class SchwarzschildPath : public RayPath
{
private:
    const vec3f _center;
    const float _radius;

    vec3f _acceleration(const vec3f& x, float h_squared) const;

public:
    SchwarzschildPath(const vec3f& center, float radius);

    End follow(const Accelerator& scene, Ray3f& ray, const Range& rng, HitRecord& rec) const;
    bool hides(const Ray3f& ray, float max_dist) const;
    bool bends() const { return true; }
};

#endif
