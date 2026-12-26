#ifndef RAYPATH_HPP
# define RAYPATH_HPP

# include "accel/Accelerator.hpp"

// The way light travels through the scene. Rays are followed from the viewer
// backwards. The queries do not change the object, so threads can share it.
class RayPath
{
private:
    // non copyable
    RayPath(const RayPath& rhs);
    RayPath& operator=(const RayPath& rhs);

protected:
    RayPath() {}

public:
    enum End
    {
        HIT,      // reached a shape
        ESCAPED,  // left the scene
        CAPTURED  // swallowed: no light comes from there
    };

    virtual ~RayPath() {}

    // Follows the ray from its origin. On return ray is the last straight piece
    // followed: its direction is the one the light arrives with, and on a hit
    // rec.t is measured along it
    virtual End follow(const Accelerator& scene, Ray3f& ray, const Range& rng,
        HitRecord& rec) const = 0;

    // true if the path itself hides what is at distance max_dist along a
    // straight ray; used for the shadows, which stay straight
    virtual bool hides(const Ray3f& ray, float max_dist) const;

    // true if neighbouring pixels may see unrelated things, so that they
    // cannot be interpolated
    virtual bool bends() const = 0;
};

#endif
