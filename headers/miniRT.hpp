/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/08 10:58:52 by jceia             #+#    #+#             */
/*   Updated: 2022/03/09 22:20:48 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <iostream>
# include <string>
# include <sstream>
# include <stdexcept>
# include "hittable/AHittable.hpp"
# include "hittable/Sphere.hpp"
# include "hittable/Plane.hpp"
# include "hittable/Triangle.hpp"
# include "hittable/Cone.hpp"
# include "hittable/Cylinder.hpp"
# include "hittable/Disk.hpp"
# include "hittable/Parallelogram.hpp"
# include "Scenario.hpp"


# ifndef M_PI
#  define M_PI 3.14159265358979323846
# endif

// Reads the scene file into the scenario
void update_scenario_from_file(Scenario& scenario, const std::string& fname);

// throws std::runtime_error with the message if the condition is false
void require(bool condition, const char* message);

/*
 * UTILS
 */

float		clamp_unit(float x);
unsigned char	to_byte(float x);
void 		write_bmp(std::ostream& out, int width, int height, const vec3f *pixels);

vec3f	vec3d_noise(const vec3f& p);
vec3f	perturb_normal(const vec3f& direction, const vec3f& normal, const vec3f& offset);


#endif
