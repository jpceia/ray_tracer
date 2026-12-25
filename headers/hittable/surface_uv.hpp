#ifndef SURFACE_UV_HPP
# define SURFACE_UV_HPP

# include "Vector.hpp"

// Coordinates shared by several shapes. An image reads correctly when seen from
// the side the normal points to, or from outside a solid.

// flat surface through origin: tiles of side scale, one centered on the origin
void flat_uv(const vec3f& p, const vec3f& origin, const vec3f& normal, float scale,
    float& u, float& v);

// around an axis: u is the angle, 0.5 facing -z, and v the height
void wrapped_uv(const vec3f& p, const vec3f& base, const vec3f& axis, float height,
    float scale, float& u, float& v);

#endif
