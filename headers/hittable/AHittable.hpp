/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AHittable.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/17 23:28:19 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 09:41:45 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AHITTABLE_HPP
# define AHITTABLE_HPP

# include "Vector.hpp"
# include "Range.hpp"
# include "Ray.hpp"

//struct Range;
//struct HitRecord;

class AHittable;
class Texture;
class Relief;
struct BoundingBox;

struct HitRecord
{
	vec3f   	p;
    vec3f       surface_point; // where the material is read: p unless relief moves it
	vec3f    	normal;
	vec3f    	geometric_normal; // unperturbed, facing the incoming ray
	vec3f    	reflected;
    AHittable*	hittable;
	float		t;
};


struct Material
{
    vec3f   color;
	float	ambient;
	float	diffusion;
	float	specular;
	float   shininess;
	float	mirror;
	float	wrinkle;
    const Texture* texture; // multiplies the colour; owned by the scene, or NULL
    float   texture_scale; // size of one image on the surface
    const Relief* relief; // owned by the scene, or NULL

    Material();
};

class AHittable
{
private:
    const std::string _name;
    const Material _material;

    // Non-assignable
    AHittable& operator=(const AHittable& rhs);

public:
    AHittable(const AHittable& rhs);
    AHittable(const std::string& _name, const Material& material);
    
    virtual ~AHittable();

    virtual bool hit(const Ray3f& ray, const Range& t_rng, HitRecord& rec) const = 0;

    // box around the shape, or NULL if the shape is infinite
    virtual const BoundingBox* bounds() const;

    // position in the texture of a point of the surface, for images of the given
    // size. Planes and disks measure it in world units, other shapes in
    // fractions of the surface
    virtual void surface_uv(const vec3f& p, float scale, float& u, float& v) const = 0;

    Material getMaterial() const;

    std::string getName() const;
};


#endif
