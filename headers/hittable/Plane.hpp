/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Plane.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/17 23:30:15 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 15:17:10 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLANE_HPP
# define PLANE_HPP

# include "AHittable.hpp"

struct PlaneArgs
{
    vec3f point;
    vec3f normal;
    Material material;
};

class Plane : public AHittable
{
private:
    // non-assignable
    Plane& operator=(const Plane& rhs) { (void)rhs; return *this; };

    const vec3f _base;
    const vec3f _normal;

public:
    Plane(const Plane& rhs);
    Plane(const PlaneArgs& args);
    virtual ~Plane() {}
    void surface_uv(const vec3f& p, float scale, float& u, float& v) const;
    bool hit(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const;
};

#endif
