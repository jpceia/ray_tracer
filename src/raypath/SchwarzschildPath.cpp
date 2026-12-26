#include <algorithm>
#include <cmath>
#include "raypath/SchwarzschildPath.hpp"

// length of a step, as a fraction of the distance to the centre
static const float STEP = 0.03f;
// a ray moving away is taken as straight beyond this many radii and, as a weak
// hole has a small radius, this many times the distance at which it passes
static const float PASSED = 10.0f;
static const float FAR_AWAY = 100.0f;
// a ray still turning after this many steps is taken as swallowed
static const int MAX_STEPS = 2000;

SchwarzschildPath::SchwarzschildPath(const std::vector<BlackHole>& holes) :
    _holes(holes)
{
}

vec3f SchwarzschildPath::_acceleration(const vec3f& p, const std::vector<float>& h_squared) const
{
    vec3f total;

    for (std::size_t i = 0; i < _holes.size(); ++i)
    {
        const vec3f x = p - _holes[i].center;
        const float r_squared = x.lengthSquared();
        total += x * (-1.5f * _holes[i].radius * h_squared[i]
            / (r_squared * r_squared * x.length()));
    }
    return total;
}

RayPath::End SchwarzschildPath::follow(const Accelerator& scene, Ray3f& ray, const Range& rng,
    HitRecord& rec) const
{
    vec3f p = ray.getOrigin();
    vec3f v = ray.getDirection(); // its length changes along the way
    std::vector<float> h_squared(_holes.size());
    float min_t = rng.min; // to leave the surface the ray starts on

    for (int step = 0; step < MAX_STEPS; ++step)
    {
        float nearest = 0;
        bool leaving = true; // far from every hole and moving away
        for (std::size_t i = 0; i < _holes.size(); ++i)
        {
            const vec3f x = p - _holes[i].center;
            const float r = x.length();
            if (r <= _holes[i].radius)
                return CAPTURED;
            if (i == 0 || r < nearest)
                nearest = r;
            h_squared[i] = rt::cross(x, v).lengthSquared();
            const float passing = std::sqrt(h_squared[i] / v.lengthSquared());
            leaving = leaving && r > FAR_AWAY * _holes[i].radius && r > PASSED * passing
                && rt::dot(x, v) > 0;
        }
        if (leaving)
        {
            ray = Ray3f(p, v);
            return scene.closest(ray, Range(min_t, rng.max), rec) ? HIT : ESCAPED;
        }
        const float dl = STEP * nearest / v.length();
        const vec3f a = _acceleration(p, h_squared);
        const vec3f next = p + v * dl + a * (0.5f * dl * dl);
        v += (a + _acceleration(next, h_squared)) * (0.5f * dl);

        const vec3f segment = next - p;
        const Ray3f piece(p, segment);
        if (scene.closest(piece, Range(min_t, segment.length()), rec))
        {
            ray = piece;
            return HIT;
        }
        p = next;
        min_t = 0;
    }
    return CAPTURED;
}

bool SchwarzschildPath::hides(const Ray3f& ray, float max_dist) const
{
    for (std::size_t i = 0; i < _holes.size(); ++i)
    {
        const vec3f& center = _holes[i].center;
        const float closest = std::max(0.0f,
            std::min(max_dist, rt::dot(center - ray.getOrigin(), ray.getDirection())));
        if ((ray.getPointAt(closest) - center).lengthSquared()
                < _holes[i].radius * _holes[i].radius)
            return true;
    }
    return false;
}
