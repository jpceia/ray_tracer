#include <algorithm>
#include "raypath/SchwarzschildPath.hpp"

// length of a step, as a fraction of the distance to the centre
static const float STEP = 0.03f;
// beyond this many radii the rest of the way is taken as straight
static const float FAR_AWAY = 100.0f;
// a ray still turning after this many steps is taken as swallowed
static const int MAX_STEPS = 2000;

SchwarzschildPath::SchwarzschildPath(const vec3f& center, float radius) :
    _center(center), _radius(radius)
{
}

vec3f SchwarzschildPath::_acceleration(const vec3f& x, float h_squared) const
{
    const float r_squared = x.lengthSquared();
    const float r = x.length();
    return x * (-1.5f * _radius * h_squared / (r_squared * r_squared * r));
}

RayPath::End SchwarzschildPath::follow(const Accelerator& scene, Ray3f& ray, const Range& rng,
    HitRecord& rec) const
{
    vec3f x = ray.getOrigin() - _center;
    vec3f v = ray.getDirection(); // its length changes along the way
    const float h_squared = rt::cross(x, v).lengthSquared();
    float min_t = rng.min; // to leave the surface the ray starts on

    for (int step = 0; step < MAX_STEPS; ++step)
    {
        const float r = x.length();
        if (r <= _radius)
            return CAPTURED;
        if (r > FAR_AWAY * _radius && rt::dot(x, v) > 0)
        {
            ray = Ray3f(_center + x, v);
            return scene.closest(ray, Range(min_t, rng.max), rec) ? HIT : ESCAPED;
        }
        const float dl = STEP * r / v.length();
        const vec3f a = _acceleration(x, h_squared);
        const vec3f next = x + v * dl + a * (0.5f * dl * dl);
        v += (a + _acceleration(next, h_squared)) * (0.5f * dl);

        const vec3f segment = next - x;
        const Ray3f piece(_center + x, segment);
        if (scene.closest(piece, Range(min_t, segment.length()), rec))
        {
            ray = piece;
            return HIT;
        }
        x = next;
        min_t = 0;
    }
    return CAPTURED;
}

bool SchwarzschildPath::hides(const Ray3f& ray, float max_dist) const
{
    const float closest = std::max(0.0f,
        std::min(max_dist, rt::dot(_center - ray.getOrigin(), ray.getDirection())));
    return (ray.getPointAt(closest) - _center).lengthSquared() < _radius * _radius;
}
