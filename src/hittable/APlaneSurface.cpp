/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   APlaneSurface.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/21 15:08:05 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 15:11:35 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hittable/APlaneSurface.hpp"

vec3f coedge(const vec3f& edge, const vec3f& other)
{
    vec3f n = rt::cross(edge, other);
    return rt::cross(other, n) / n.lengthSquared();
}

APlaneSurface::APlaneSurface(const APlaneSurface& rhs) :
    BoundedHittable(rhs),
    _base(rhs._base),
    _normal(rhs._normal)
{
}

APlaneSurface::APlaneSurface(
    const std::string& name,
    const Material& mat,
    const vec3f &base,
    const vec3f &normal,
    const BoundingBox& box) :
    BoundedHittable(name, mat, box),
    _base(base),
    _normal(normal)
{
}

/*
* Checks if a ray hits a plane
* Plane equation: < p - p0 , n > = 0
* Ray equation: r(t) = r0 + t * d, t > 0
* 
* Merging the two we get the following equation
*   <t * d + r0 - p0, n > = 0
* Equiv. to:
*   t = - <v,n> / <d,n>
* with v = r0 - p0
*/
bool hit_plane(const Ray3f& ray, const vec3f& base, const vec3f& normal,
    const Range& t_rng, HitRecord& rec)
{
    float dot_prod = rt::dot(ray.getDirection(), normal);
    if (dot_prod == 0)
        return false;
    rec.t = -rt::dot(ray.getOrigin() - base, normal) / dot_prod;
    if (!t_rng.contains(rec.t))
        return false;
    rec.p = ray.getPointAt(rec.t);
    rec.normal = normal;
    return true;
}

bool APlaneSurface::_hit_shape(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const
{
    return hit_plane(ray, _base, _normal, t_rng, rec) && _check_boundary(rec.p);
}
