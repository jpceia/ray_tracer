#include <cmath>
#include "hittable/surface_uv.hpp"
#include "miniRT.hpp"

static vec3f unit(float x, float y, float z)
{
    vec3f v;
    v[0] = x;
    v[1] = y;
    v[2] = z;
    return v;
}

void flat_uv(const vec3f& p, const vec3f& origin, const vec3f& normal, float scale,
    float& u, float& v)
{
    const vec3f n = vec3f(normal).normalize();
    vec3f right;

    if (std::fabs(n[1]) > 0.9f) // floor or ceiling
    {
        right = unit(-1, 0, 0);
        right = (right - n * rt::dot(right, n)).normalize();
    }
    else // wall: horizontal
        right = rt::cross(unit(0, 1, 0), n).normalize();
    const vec3f up = rt::cross(n, right);
    const vec3f d = p - origin;
    u = rt::dot(d, right) / scale + 0.5f;
    v = rt::dot(d, up) / scale + 0.5f;
}

void wrapped_uv(const vec3f& p, const vec3f& base, const vec3f& axis, float height,
    float scale, float& u, float& v)
{
    const vec3f d = p - base;
    vec3f front = unit(0, 0, -1);
    if (std::fabs(axis[2]) > 0.999f)
        front = unit(0, -1, 0);
    front = (front - axis * rt::dot(front, axis)).normalize();
    const vec3f right = rt::cross(axis, front);

    float angle = std::atan2(rt::dot(d, right), rt::dot(d, front));
    u = static_cast<float>(angle / (2 * M_PI) + 0.5) / scale;
    v = rt::dot(d, axis) / height / scale;
}
