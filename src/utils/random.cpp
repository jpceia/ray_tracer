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

/*
** Scrambles the bits of an integer (32-bit finalizer of MurmurHash3).
** The xor-shifts fold the high bits into the low ones and the multiplications
** spread the low bits upwards, so that almost equal inputs give unrelated
** outputs. Note that mix(0) == 0.
*/
static unsigned int mix(unsigned int h)
{
	h ^= h >> 16;
	h *= 0x85ebca6bu;
	h ^= h >> 13;
	h *= 0xc2b2ae35u;
	h ^= h >> 16;
	return (h);
}

/*
** Returns the 32 bits of a float as they are stored, without converting the
** value: 1.0f gives 0x3F800000, not 1. memcpy is the well defined way to do
** this in C++ (casting the pointer would break the aliasing rules).
*/
static unsigned int float_bits(float x)
{
	unsigned int	bits;

	std::memcpy(&bits, &x, sizeof(bits));
	return (bits);
}

/*
** Pseudo-random unit vector derived from a point in space, used to perturb the
** normal of rough surfaces (the "wrinkle" material property).
**
** It is not random: the same point always gives the same vector. Unlike rand(),
** there is no state shared between threads, so there is no contention and the
** same binary always renders the same image. Another compiler or other flags
** may round the point differently and change the grain.
**
** The directions are not exactly uniform over the sphere (they come from a
** cube, so the corners are slightly favoured), which does not show in the
** wrinkle effect.
*/
vec3f	vec3d_noise(const vec3f& p)
{
	unsigned int	seed;
	vec3f			v;

	// hash the three coordinates into one seed; nesting the calls makes the
	// order matter, so (1, 2, 3) and (3, 2, 1) get different seeds
	seed = mix(float_bits(p[0]) ^ mix(float_bits(p[1]) ^ mix(float_bits(p[2]))));
	// one hash per component: 0x9e3779b9 (2^32 / golden ratio) keeps the three
	// inputs apart. Dividing by half of UINT_MAX maps the result to [0, 2]
	for (unsigned int i = 0; i < 3; ++i)
		v[i] = mix(seed + (i + 1) * 0x9e3779b9u) / 2147483647.5f - 1; // [-1, 1]
	return (v.normalize());
}
