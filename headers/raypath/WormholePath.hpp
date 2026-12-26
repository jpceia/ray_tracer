#ifndef WORMHOLEPATH_HPP
# define WORMHOLEPATH_HPP

# include "raypath/RayPath.hpp"

// Light through an Ellis (Morris-Thorne) wormhole. l is the distance along the
// tunnel, 0 at the throat, and r = sqrt(l^2 + b^2) the radius of the sphere
// there, b being the radius of the throat. A ray stays in a plane, where
//
//     l'' = h^2 l / r^4        phi' = h / r^2
//
// with h the distance at which it would pass the centre if it were straight.
// With h < b it goes through.
//
// The exact solution joins two separate spaces. Here both mouths are in the
// same room, an approximation: a ray is bent by the nearest mouth and, at the
// throat, goes on from the other one. It leaves it turned half a turn around
// the vertical axis, so that a mouth looks like a window onto what is behind
// the other.
class WormholePath : public RayPath
{
private:
    const vec3f _first;
    const vec3f _second;
    const float _radius; // of the throat

public:
    WormholePath(const vec3f& first, const vec3f& second, float radius);

    End follow(const Accelerator& scene, Ray3f& ray, const Range& rng, HitRecord& rec) const;
    bool hides(const Ray3f& ray, float max_dist) const;
    bool bends() const { return true; }
};

#endif
