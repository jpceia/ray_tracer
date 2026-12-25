/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Plane.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/02/12 15:10:31 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 15:24:23 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hittable/Plane.hpp"
#include "hittable/surface_uv.hpp"
#include "hittable/APlaneSurface.hpp"

Plane::Plane(const PlaneArgs& args) :
    AHittable("Plane", args.material),
    _base(args.point),
    _normal(args.normal)
{
}

Plane::Plane(const Plane& rhs) :
    AHittable(rhs),
    _base(rhs._base),
    _normal(rhs._normal)
{
}

bool Plane::hit(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const
{
    return hit_plane(ray, _base, _normal, t_rng, rec);
}

void Plane::surface_uv(const vec3f& p, float scale, float& u, float& v) const
{
    flat_uv(p, _base, _normal, scale, u, v);
}
