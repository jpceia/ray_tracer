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
#include <cstring>
#include <memory>
#include <string>
#include "accel/create_accelerator.hpp"
#include "sampling/create_sampler.hpp"
#include "task/hardware_threads.hpp"
#include <algorithm>
#include <stdexcept>

// Keeps width * height and the pixel buffers well inside the range of an int
static const long MIN_SIZE = 8;
static const long MAX_SIZE = 16384;

static const long MAX_THREADS = 256;
static const char ACCEL_OPTION[] = "--accel=";
static const char SAMPLING_OPTION[] = "--sampling=";

// true if the argument is this option, whose value is then stored
static bool	parse_option(const char* argument, const char* option, std::string& value)
{
	std::size_t	length = std::strlen(option);

	if (std::strncmp(argument, option, length) != 0)
		return (false);
	value = argument + length;
	return (true);
}

// true if the text is a whole number inside [min, max]
static bool	parse_int(const char* text, long min, long max, int& result)
{
	char*	end;
	long	value = std::strtol(text, &end, 10);

	if (end == text || *end != '\0' || value < min || value > max)
		return (false);
	result = static_cast<int>(value);
	return (true);
}

int	main(int argc, char **argv)
{
	ScenarioArgs	args;

	// take the options out, so that only the positional arguments remain
	std::string	accel = DEFAULT_ACCELERATOR;
	std::string	sampling = DEFAULT_SAMPLER;
	int			count = 1;
	for (int i = 1; i < argc; ++i)
	{
		if (!parse_option(argv[i], ACCEL_OPTION, accel)
				&& !parse_option(argv[i], SAMPLING_OPTION, sampling))
			argv[count++] = argv[i];
	}
	argc = count;

	if (argc != 3 && argc != 5 && argc != 6)
	{
		std::cerr << "Usage: ./ray_tracer <input_file> <output_file> [width height [threads]]"
			<< " [" << ACCEL_OPTION << ACCELERATOR_NAMES << "]"
			<< " [" << SAMPLING_OPTION << SAMPLER_NAMES << "]" << std::endl;
		return (EXIT_FAILURE);
	}
	args.width = 1080;
	args.height = 720;
	args.n_threads = static_cast<int>(std::min<long>(hardware_threads(), MAX_THREADS));
	if (argc >= 5 && (!parse_int(argv[3], MIN_SIZE, MAX_SIZE, args.width)
			|| !parse_int(argv[4], MIN_SIZE, MAX_SIZE, args.height)))
	{
		std::cerr << "Width and height must be integers between "
			<< MIN_SIZE << " and " << MAX_SIZE << std::endl;
		return (EXIT_FAILURE);
	}
	if (argc == 6 && !parse_int(argv[5], 1, MAX_THREADS, args.n_threads))
	{
		std::cerr << "The number of threads must be between 1 and " << MAX_THREADS << std::endl;
		return (EXIT_FAILURE);
	}
	std::auto_ptr<Accelerator> accelerator(create_accelerator(accel));
	if (accelerator.get() == NULL)
	{
		std::cerr << "The accelerator must be one of " << ACCELERATOR_NAMES << std::endl;
		return (EXIT_FAILURE);
	}
	std::auto_ptr<Sampler> sampler(create_sampler(sampling));
	if (sampler.get() == NULL)
	{
		std::cerr << "The sampling must be one of " << SAMPLER_NAMES << std::endl;
		return (EXIT_FAILURE);
	}
	args.n_reflections = 3;
	args.n_antialias = 2;
	try
	{
		Scenario scenario(args);
		scenario.setAccelerator(accelerator.release());
		scenario.setSampler(sampler.release());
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
