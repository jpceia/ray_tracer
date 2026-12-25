/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/08 04:07:55 by jceia             #+#    #+#             */
/*   Updated: 2022/01/22 03:54:21 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.hpp"
#include <iostream>
#include <cstdlib>
#include <stdexcept>

int	main(int argc, char **argv)
{
	ScenarioArgs	args;

	if (argc != 3 && argc != 5)
	{
		std::cerr << "Usage: ./ray_tracer <input_file> <output_file> [width height]" << std::endl;
		return (EXIT_FAILURE);
	}
	args.width = (argc == 5) ? std::atoi(argv[3]) : 1080;
	args.height = (argc == 5) ? std::atoi(argv[4]) : 720;
	if (args.width < 8 || args.height < 8)
	{
		std::cerr << "Width and height must be at least 8" << std::endl;
		return (EXIT_FAILURE);
	}
	args.n_reflections = 3;
	args.n_antialias = 2;
	try
	{
		Scenario scenario(args);
		update_scenario_from_file(scenario, argv[1]); // parse scenario
		scenario.draw(argv[2]);
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
