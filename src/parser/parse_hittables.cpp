/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_hittables.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/08 12:26:46 by jceia             #+#    #+#             */
/*   Updated: 2022/02/12 15:48:25 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sstream>
#include "miniRT.hpp"
#include "scene/items.hpp"


AHittable *parse_hittable(const std::string& type, std::stringstream& ss)
{
	if (type == "sp")
		return (parse_sphere(ss));
	else if (type == "pl")
		return (parse_plane(ss));
	else if (type == "cy")
		return (parse_cylinder(ss));
	else if (type == "pa")
	    return (parse_parallelogram(ss));
	else if (type == "tr")
		return (parse_triangle(ss));
	else if (type == "di")
		return (parse_disk(ss));
	else if (type == "co")
		return (parse_cone(ss));
	else
		throw std::runtime_error("Unknown object type: " + type);
}

AHittable*	parse_cone(std::stringstream& ss)
{
	ConeArgs	args;

	ss >> args.base >> args.direction;
	args.radius = read_float(ss);
	args.height = read_float(ss);
	args.material = parse_material(ss);
	return (make_cone(args));
}

AHittable*	parse_cylinder(std::stringstream& ss)
{
	CylinderArgs	args;

	ss >> args.base >> args.direction;
	args.radius = read_float(ss);
	args.height = read_float(ss);
	args.material = parse_material(ss);
	return (make_cylinder(args));
}

AHittable*	parse_disk(std::stringstream& ss)
{
	DiskArgs	args;

	ss >> args.center >> args.normal;
	args.radius = read_float(ss);
	args.material = parse_material(ss);
	return (make_disk(args));
}

AHittable*	parse_plane(std::stringstream& ss)
{
	PlaneArgs	args;

	ss >> args.point >> args.normal;
	args.material = parse_material(ss);
	return (make_plane(args));
}

AHittable*	parse_sphere(std::stringstream& ss)
{
	SphereArgs	args;

	ss >> args.center;
	args.radius = read_float(ss);
	args.material = parse_material(ss);
	return (make_sphere(args));
}

AHittable*	parse_triangle(std::stringstream& ss)
{
	TriangleArgs	args;

	ss >> args.vertex[0] >> args.vertex[1] >> args.vertex[2];
	args.material = parse_material(ss);
	return (make_triangle(args));
}

AHittable*	parse_parallelogram(std::stringstream& ss)
{
	ParallelogramArgs	args;

	ss >> args.vertex[0] >> args.vertex[1] >> args.vertex[2];
	args.material = parse_material(ss);
	return (make_parallelogram(args));
}
