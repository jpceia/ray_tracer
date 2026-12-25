/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_items.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/08 12:29:55 by jceia             #+#    #+#             */
/*   Updated: 2022/02/12 13:05:55 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.hpp"
#include "Vector.hpp"
#include "Camera.hpp"
#include "Light.hpp"
#include "Scenario.hpp"

AmbientLight	parse_ambient_light(std::stringstream &ss)
{
	AmbientLight amb;

	amb.ratio = read_float(ss);
	amb.color = parse_rgb(ss);
	return amb;
}

Camera parse_camera(std::stringstream &ss)
{
	CameraArgs args;
	ss >> args.ref.position >> args.ref.forward;
	args.fov = read_float(ss);
	return Camera(args);
}

Light parse_light(std::stringstream& ss)
{
	LightArgs args;
	ss >> args.position;
	args.intensity = read_float(ss);
	args.color = vec3f(1.0f); // white unless a colour is given
	if (!at_line_end(ss))
		args.color = parse_rgb(ss);
	return Light(args);
}
