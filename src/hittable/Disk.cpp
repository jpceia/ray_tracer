/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Disk.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/21 15:16:59 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 13:36:51 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hittable/Disk.hpp"
#include "hittable/surface_uv.hpp"


// a disk reaches r * sqrt(1 - n_i^2) from its center along the axis i
static BoundingBox disk_box(const vec3f& center, const vec3f& normal, float radius)
{
    vec3f extent;
    for (std::size_t i = 0; i < 3; ++i)
        extent[i] = radius * std::sqrt(std::max(0.0f, 1 - normal[i] * normal[i]));
    BoundingBox box;
    box.extend(center - extent);
    box.extend(center + extent);
    return box;
}

Disk::Disk(const DiskArgs& args) :
    BoundedHittable("Disk", args.material, disk_box(args.center, args.normal.normalize(), args.radius)),
    _center(args.center),
    _normal(args.normal.normalize()),
    _radius(args.radius),
    _radius_sq(args.radius * args.radius)
{
}

// non copyable
Disk::Disk(const Disk& rhs) :
    BoundedHittable(rhs),
    _center(rhs._center),
    _normal(rhs._normal),
    _radius(rhs._radius),
    _radius_sq(rhs._radius_sq)
{
}

Disk& Disk::operator=(const Disk& rhs)
{
    (void)rhs;
    return *this;
}


bool Disk::_hit_shape(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const
{
    rec.normal = _normal;
    float dot_prod = rt::dot(ray.getDirection(), _normal);
    if (dot_prod == 0)
        return false;
    vec3f v = ray.getOrigin() - _center;
    rec.t = -rt::dot(v, _normal) / dot_prod;
    if (!t_rng.contains(rec.t))
        return false;
    rec.p = ray.getPointAt(rec.t);
    return (_center - rec.p).lengthSquared() <= _radius_sq;
}

void Disk::surface_uv(const vec3f& p, float scale, float& u, float& v) const
{
    flat_uv(p, _center, _normal, scale, u, v);
}
