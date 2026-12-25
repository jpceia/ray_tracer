/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Sphere.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/17 23:30:39 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 14:45:21 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SPHERE_HPP
# define SPHERE_HPP

# include "BoundedHittable.hpp"

struct SphereArgs
{
    vec3f center;
    float radius;
    Material material;
};

class Sphere : public BoundedHittable
{
private:
    const vec3f _center;
    const float _radius_sq;

    // non-assignable
    Sphere& operator=(const Sphere& rhs);

    vec3f _get_normal(const vec3f& p) const;

    bool _hit_shape(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const;

public:
    Sphere(const SphereArgs& args);
    Sphere(const Sphere& rhs);
    virtual ~Sphere() {}
    void surface_uv(const vec3f& p, float scale, float& u, float& v) const;
};

#endif
