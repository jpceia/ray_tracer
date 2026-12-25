/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Sphere.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/21 15:05:31 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 14:49:40 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hittable/Sphere.hpp"

Sphere::Sphere(const SphereArgs& args) :
    AHittable("Sphere", args.material),
    _center(args.center),
    _radius_sq(args.radius * args.radius)
{}

Sphere::Sphere(const Sphere& rhs) :
    AHittable(rhs.getName(), rhs.getMaterial()),
    _center(rhs._center),
    _radius_sq(rhs._radius_sq)
{
}

Sphere& Sphere::operator=(const Sphere& rhs)
{
    (void)rhs;
    return *this;
}

vec3f Sphere::_get_normal(const vec3f& p) const
{
    return p - _center;
}

/*
* Checks if a ray hits a sphere
* Sphere equation: || p - p0 || = R
* Ray equation: r(t) = r0 + t * d, t > 0
* 
* Hence we have a 2nd degree equation
* <d,d> t^2 + 2 <r0 - p0, d> t + <r0 - p0, r0 - p0> - R^2 = 0
* 
* In this case
* a = <d,d> = 1 (direction in ray is an unit vector)
* v = r0 - p0
* h = <v, d>
* t = -h +- sqrt(disc)
* disc = h * h - <v,v> + R^2 = R^2 - || v - h * d ||^2
*/
bool Sphere::hit(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const
{
    vec3f v = ray.getOrigin() - _center;

    // Computing b*b - 4ac directly loses all precision for distant spheres,
    // so use the distance from the center to the line of the ray instead
    float h = rt::dot(v, ray.getDirection());
    vec3f closest = v - ray.getDirection() * h;
    float disc = _radius_sq - closest.lengthSquared();
    if (disc < 0)
        return false;
    float half_chord = std::sqrt(disc);
    Range rng(-h - half_chord, -h + half_chord);
    if (rng.min > t_rng.max || rng.max < t_rng.min)
        return false;
    if (rng.min >= t_rng.min)
        rec.t = rng.min;
    else if (rng.max <= t_rng.max)
        rec.t = rng.max;
    else
        return false;
    rec.p = ray.getPointAt(rec.t);
    rec.normal = _get_normal(rec.p).normalize();
    return true;
}
