/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parallelogram.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/21 14:53:08 by jpceia            #+#    #+#             */
/*   Updated: 2022/02/12 15:45:59 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hittable/Parallelogram.hpp"

static BoundingBox parallelogram_box(const vec3f* v)
{
    BoundingBox box;
    for (std::size_t i = 0; i < 3; ++i)
        box.extend(v[i]);
    box.extend(v[1] + v[2] - v[0]);
    return box;
}

Parallelogram::Parallelogram(const ParallelogramArgs& args) :
    APlaneSurface(
        "Parallelogram",
        args.material,
        args.vertex[0],
        rt::cross(
            args.vertex[1] - args.vertex[0],
            args.vertex[2] - args.vertex[0]
        ).normalize(),
        parallelogram_box(args.vertex)),
    _coedge1(coedge(args.vertex[1] - args.vertex[0], args.vertex[2] - args.vertex[0])),
    _coedge2(coedge(args.vertex[2] - args.vertex[0], args.vertex[1] - args.vertex[0]))
{
}

Parallelogram::Parallelogram(const Parallelogram& rhs) :
    APlaneSurface(rhs),
    _coedge1(rhs._coedge1),
    _coedge2(rhs._coedge2)
{
}

bool Parallelogram::_check_boundary(const vec3f& p) const
{
    vec3f v = p - _base;
    float x = v.dot(_coedge1);
    float y = v.dot(_coedge2);
    return !(x < 0 || y < 0 || x > 1 || y > 1);
}

void Parallelogram::surface_uv(const vec3f& p, float scale, float& u, float& v) const
{
    u = rt::dot(p - _base, _coedge1) / scale;
    v = rt::dot(p - _base, _coedge2) / scale;
}
