/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Referencial.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/22 04:36:12 by jpceia            #+#    #+#             */
/*   Updated: 2022/03/11 16:19:00 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Referencial.hpp"

Referencial::Referencial()
{
    _forward[2] = 1.0f;
    _up[1] = 1.0f;
    _right[0] = -1.0f;
}

Referencial::Referencial(const ReferencialArgs& args)
{
    _position = args.position;
    _forward = args.forward.normalize();
    _up = args.up;
    // no usable up vector: pick a world axis that is not parallel to forward
    if (rt::cross(_forward, _up).lengthSquared() < 1e-6f)
    {
        _up = vec3f();
        if (std::fabs(_forward[1]) > 0.999f)
            _up[2] = 1.0f;
        else
            _up[1] = 1.0f;
    }
    _right = rt::cross(_forward, _up).normalize();
    _up = rt::cross(_right, _forward).normalize(); // ensure orthogonality
}

Referencial& Referencial::operator=(const Referencial& rhs)
{
    if (this != &rhs)
    {
        _position = rhs._position;
        _forward = rhs._forward;
        _up = rhs._up;
        _right = rhs._right;
    }
    return *this;
}

// ----------------------------------------------------------------------------
//                                  Getters
// ----------------------------------------------------------------------------

vec3f Referencial::getPosition() const { return _position; }
vec3f Referencial::getForward() const { return _forward; }
vec3f Referencial::getUp() const { return _up; }
vec3f Referencial::getRight() const { return _right; }
