#ifndef SCHWARZSCHILDPATH_HPP
# define SCHWARZSCHILDPATH_HPP

# include <vector>
# include "raypath/RayPath.hpp"

struct BlackHole
{
    vec3f center;
    float radius; // of the event horizon
};

// Light around black holes that do not rotate. Around one of them the path
// obeys, in its plane,
//
//     u'' + u = 3/2 radius u^2        with u = 1 / r
//
// which in space is the motion under the acceleration
//
//     a = -3/2 radius h^2 x / |x|^5   with h = |x cross v|, constant on a ray
//
// It is integrated in steps that grow with the distance, and each step is
// tested against the scene as a straight segment.
//
// With several holes their accelerations are added. That is an approximation:
// general relativity has no such exact solution, and it gets worse the closer
// the holes are to each other.
class SchwarzschildPath : public RayPath
{
private:
    const std::vector<BlackHole> _holes;

    vec3f _acceleration(const vec3f& p, const std::vector<float>& h_squared) const;

public:
    SchwarzschildPath(const std::vector<BlackHole>& holes);

    End follow(const Accelerator& scene, Ray3f& ray, const Range& rng, HitRecord& rec) const;
    bool hides(const Ray3f& ray, float max_dist) const;
    bool bends() const { return true; }
};

#endif
