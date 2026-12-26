#ifndef WORMHOLEPATH_HPP
# define WORMHOLEPATH_HPP

# include "raypath/RayPath.hpp"

// Light through an Ellis (Morris-Thorne) wormhole. l is the distance along the
// tunnel, 0 at the throat, and r = sqrt(l^2 + b^2) the radius of the sphere
// there, b being the radius of the throat. If psi is the angle between a ray
// and the direction away from the centre, then along the ray
//
//     l' = cos(psi)     the ray turns towards the centre at sin(psi) (r - l) / r^2
//
// A ray going through is one with r sin(psi) < b.
//
// The exact solution joins two separate spaces. Here both mouths are in the
// same room, an approximation: every ray is turned by both, and at the throat
// of one goes on from the other. It leaves it turned half a turn around the
// vertical axis, so that a mouth looks like a window onto what is behind the
// other.
class WormholePath : public RayPath
{
private:
    const vec3f _first;
    const vec3f _second;
    const float _radius; // of the throat

    // l at distance r from the centre of a mouth
    float _along(float r) const;
    // how the direction v changes per unit of length at p
    vec3f _turning(const vec3f& p, const vec3f& v) const;

public:
    WormholePath(const vec3f& first, const vec3f& second, float radius);

    End follow(const Accelerator& scene, Ray3f& ray, const Range& rng, HitRecord& rec) const;
    bool hides(const Ray3f& ray, float max_dist) const;
    bool bends() const { return true; }
};

#endif
