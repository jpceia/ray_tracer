#ifndef BOUNDEDHITTABLE_HPP
# define BOUNDEDHITTABLE_HPP

# include "AHittable.hpp"
# include "accel/BoundingBox.hpp"

// A shape of finite size. The ray is tested against its box before the shape.
class BoundedHittable : public AHittable
{
private:
    const BoundingBox _box;

    // non-assignable
    BoundedHittable& operator=(const BoundedHittable& rhs);

    virtual bool _hit_shape(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const = 0;

protected:
    BoundedHittable(const std::string& name, const Material& material, const BoundingBox& box);
    BoundedHittable(const BoundedHittable& rhs);

public:
    virtual ~BoundedHittable() {}

    const BoundingBox* bounds() const;
    bool hit(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const;
};

#endif
