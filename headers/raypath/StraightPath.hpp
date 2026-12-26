#ifndef STRAIGHTPATH_HPP
# define STRAIGHTPATH_HPP

# include "raypath/RayPath.hpp"

// Light in straight lines
class StraightPath : public RayPath
{
public:
    End follow(const Accelerator& scene, Ray3f& ray, const Range& rng, HitRecord& rec) const;
    bool bends() const { return false; }
};

#endif
