/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   APlaneSurface.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/17 23:30:15 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 15:19:19 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef APLANESURFACE_HPP
# define APLANESURFACE_HPP

# include "BoundedHittable.hpp"

// Vector c such that dot(c, edge) == 1 and dot(c, other) == 0, so that
// dot(p - base, c) is the coordinate of p along edge, even if not orthogonal
vec3f coedge(const vec3f& edge, const vec3f& other);

// Intersection with the infinite plane through base, shared with Plane
bool hit_plane(const Ray3f& ray, const vec3f& base, const vec3f& normal,
    const Range& t_rng, HitRecord& rec);

// A flat polygon
class APlaneSurface : public BoundedHittable
{
private:
    // non-assignable
    APlaneSurface& operator=(const APlaneSurface& rhs) { (void)rhs; return *this; }

    virtual bool _check_boundary(const vec3f& p) const = 0;
    bool _hit_shape(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const;

protected:
    const vec3f _base;
    const vec3f _normal;

public:
    APlaneSurface(const APlaneSurface& rhs);
    APlaneSurface(
        const std::string& name,
        const Material& mat,
        const vec3f &base,
        const vec3f &normal,
        const BoundingBox& box);
    
    virtual ~APlaneSurface() {}
};

#endif
