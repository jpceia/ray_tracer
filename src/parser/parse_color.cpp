/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/20 21:05:04 by jceia             #+#    #+#             */
/*   Updated: 2022/01/22 03:36:44 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.hpp"
#include "hittable/AHittable.hpp"
#include <sstream>

vec3f	parse_rgb(std::stringstream& ss)
{
	vec3f	rgb;

	ss >> rgb;
	require(rgb[0] >= 0 && rgb[1] >= 0 && rgb[2] >= 0, "Negative colour");
	rgb /= 255.0f;
	return (rgb);
}

Material parse_material(std::stringstream& ss)
{
	Material	material;
	material.color = parse_rgb(ss);
	float *refs[6] = {
		&material.ambient,
		&material.diffusion,
		&material.specular,
		&material.shininess,
		&material.mirror, // reflection
		&material.wrinkle
	};
	// the values are optional and can be omitted from the end
	for (std::size_t i = 0; i < 6 && !at_line_end(ss); ++i)
	{
		*refs[i] = read_float(ss);
		require(*refs[i] >= 0, "Negative material value");
	}
	return material;
}
