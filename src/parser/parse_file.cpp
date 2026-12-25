/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/25 19:29:47 by jceia             #+#    #+#             */
/*   Updated: 2022/02/12 13:06:03 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sstream>
#include <memory>
#include "Scenario.hpp"
#include "miniRT.hpp"
#include "scene/SceneReader.hpp"

static void	expect_line_end(std::stringstream& ss)
{
	if (!at_line_end(ss))
		throw std::runtime_error("Unexpected extra values");
}

void	parse_data_item_from_line(Scenario& scenario, const std::string& line)
{
	std::stringstream	ss(line);
	std::string			type;

	ss >> type;
	if (type.empty() || type[0] == '#') // blank line or comment
		return ;
	if (type == "A")
	{
		AmbientLight light = parse_ambient_light(ss);
		expect_line_end(ss);
		scenario.setAmbientLight(light);
	}
	else if (type == "C")
	{
		Camera camera = parse_camera(ss);
		expect_line_end(ss);
		scenario.setCamera(camera);
	}
	else if (type == "l")
	{
		Light light = parse_light(ss);
		expect_line_end(ss);
		scenario.addLight(light);
	}
	else
	{
		AHittable* hittable = parse_hittable(type, ss);
		if (!at_line_end(ss))
		{
			delete hittable;
			expect_line_end(ss);
		}
		scenario.addHittable(hittable);
	}
}

void update_scenario_from_file(Scenario& scenario, const std::string& fname)
{
	std::auto_ptr<SceneReader>	reader(create_scene_reader(fname));

	if (reader.get() == NULL)
		throw std::runtime_error("Unexpected file extension");
	reader->read(scenario, fname);
}
