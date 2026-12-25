/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Ray.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/17 23:37:14 by jpceia            #+#    #+#             */
/*   Updated: 2022/01/21 16:34:20 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_HPP
# define RAY_HPP

# include <iostream>

namespace rt
{

template <typename T, std::size_t N>
class Ray
{
private:
    vector<T, N> _origin;
    vector<T, N> _direction;
    vector<T, N> _inverse; // 1 / direction, used by the bounding box tests

    Ray() {}
public:
    
    Ray(vector<T, N> origin, vector<T, N> direction) : _origin(origin), _direction(direction.normalize())
    {
        for (std::size_t i = 0; i < N; ++i)
            _inverse[i] = T(1) / _direction[i];
    }
    Ray(const Ray& rhs) : _origin(rhs._origin), _direction(rhs._direction), _inverse(rhs._inverse) {}
    virtual ~Ray() {}

    Ray& operator=(const Ray& rhs)
    {
        _origin = rhs._origin;
        _direction = rhs._direction;
        _inverse = rhs._inverse;
        return *this;
    }

    const vector<T, N>& getOrigin() const { return _origin; }
    const vector<T, N>& getDirection() const { return _direction; }
    const vector<T, N>& getInverseDirection() const { return _inverse; }

    vector<T, N> getPointAt(float t) const { return _origin + _direction * t; }

    vector<T, N> reflected(vector<T, N> normal) const
    {
        return _direction - (normal * 2 * rt::dot(_direction, normal));
    }
};

} // namespace rt

typedef rt::Ray<float, 3> Ray3f;

#endif
