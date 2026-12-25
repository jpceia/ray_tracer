/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   deg2eq.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/21 16:11:50 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 11:09:09 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cmath>
#include <algorithm>
#include "Range.hpp"

bool Range::contains(float x) const
{
    return (x >= min && x <= max);
}

bool Range::intersects(const Range& r) const
{
    return (contains(r.min) || contains(r.max) || r.contains(min) || r.contains(max));
}

bool deg2eq_solve(const Deg2eqParams& args, Range* rng)
{
    if (args.a == 0)
    {
        if (args.b == 0)
            return false;
        rng->min = -args.c / args.b;
        rng->max = rng->min;
        return true;
    }
    float disc = args.b * args.b - 4 * args.a * args.c;
    if (disc < 0)
        return (false);
    float sqrt_disc = std::sqrt(disc);
    // adding terms of the same sign avoids cancellation when a * c is small
    float q = -0.5f * (args.b + (args.b < 0 ? -sqrt_disc : sqrt_disc));
    if (q == 0) // only possible when b == 0 and c == 0
    {
        rng->min = 0;
        rng->max = 0;
        return (true);
    }
    rng->min = q / args.a;
    rng->max = args.c / q;
    if (rng->min > rng->max)
        std::swap(rng->min, rng->max);
    return (true);
}
