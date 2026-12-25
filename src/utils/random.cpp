/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   random.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/22 13:06:49 by jceia             #+#    #+#             */
/*   Updated: 2022/01/22 03:37:39 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstring>
#include "miniRT.hpp"

// integer finalizer from MurmurHash3
static unsigned int mix(unsigned int h)
{
	h ^= h >> 16;
	h *= 0x85ebca6bu;
	h ^= h >> 13;
	h *= 0xc2b2ae35u;
	h ^= h >> 16;
	return (h);
}

static unsigned int float_bits(float x)
{
	unsigned int	bits;

	std::memcpy(&bits, &x, sizeof(bits));
	return (bits);
}

// Pseudo-random unit vector derived from a point in space.
// It has no shared state, so it is thread safe and renders are reproducible.
vec3f	vec3d_noise(const vec3f& p)
{
	unsigned int	seed;
	vec3f			v;

	seed = mix(float_bits(p[0]) ^ mix(float_bits(p[1]) ^ mix(float_bits(p[2]))));
	for (unsigned int i = 0; i < 3; ++i)
		v[i] = mix(seed + (i + 1) * 0x9e3779b9u) / 2147483647.5f - 1; // [-1, 1]
	return (v.normalize());
}
