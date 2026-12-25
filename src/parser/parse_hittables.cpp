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
#include "hittable/AHittable.hpp"
#include "hittable/Cone.hpp"
#include "hittable/Cylinder.hpp"
#include "hittable/Disk.hpp"
#include "hittable/Plane.hpp"
#include "hittable/Sphere.hpp"
#include "hittable/Triangle.hpp"
#include "hittable/Parallelogram.hpp"


static void	require_area(const vec3f* vertex)
{
	require(rt::cross(vertex[1] - vertex[0], vertex[2] - vertex[0]).lengthSquared() > 0,
		"The vertices are aligned");
}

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

Cone	*parse_cone(std::stringstream& ss)
{
	ConeArgs args;

	ss >> args.base >> args.direction;
	args.radius = read_float(ss);
	args.height = read_float(ss);
	require(args.direction.lengthSquared() > 0, "The axis is zero");
	require(args.radius > 0 && args.height > 0, "Radius and height must be positive");
	args.direction = args.direction.normalize();
	args.material = parse_material(ss);
	return (new Cone(args));
}

Cylinder	*parse_cylinder(std::stringstream& ss)
{
	CylinderArgs	args;

	ss >> args.base >> args.direction;
	args.radius = read_float(ss);
	args.height = read_float(ss);
	require(args.direction.lengthSquared() > 0, "The axis is zero");
	require(args.radius > 0 && args.height > 0, "Radius and height must be positive");
	args.material = parse_material(ss);
	args.direction = args.direction.normalize();
	return (new Cylinder(args));
}

Disk	*parse_disk(std::stringstream& ss)
{
	DiskArgs	args;

	ss >> args.center >> args.normal;
	args.radius = read_float(ss);
	require(args.normal.lengthSquared() > 0, "The normal is zero");
	require(args.radius > 0, "The radius must be positive");
	args.material = parse_material(ss);
	return (new Disk(args));
}

Plane	*parse_plane(std::stringstream& ss)
{
	PlaneArgs args;

	ss >> args.point >> args.normal;
	require(args.normal.lengthSquared() > 0, "The normal is zero");
	args.normal = args.normal.normalize();
	args.material = parse_material(ss);
	return (new Plane(args));
}

Sphere	*parse_sphere(std::stringstream& ss)
{
	SphereArgs	args;

	ss >> args.center;
	args.radius = read_float(ss);
	require(args.radius > 0, "The radius must be positive");
	args.material = parse_material(ss);
	return (new Sphere(args));
}

Triangle *parse_triangle(std::stringstream& ss)
{
	TriangleArgs	args;

	ss >> args.vertex[0] >> args.vertex[1] >> args.vertex[2];
	require_area(args.vertex);
	args.material = parse_material(ss);
	return (new Triangle(args));
}

Parallelogram	*parse_parallelogram(std::stringstream& ss)
{
	ParallelogramArgs	args;

	ss >> args.vertex[0] >> args.vertex[1] >> args.vertex[2];
	require_area(args.vertex);
	args.material = parse_material(ss);
	return (new Parallelogram(args));
}
