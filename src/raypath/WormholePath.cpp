#include <algorithm>
#include <cmath>
#include "raypath/WormholePath.hpp"

// length of a step, as a fraction of the radius where the ray is
static const float STEP = 0.03f;
// beyond this many throat radii the rest of the way is taken as straight
static const float FAR_AWAY = 30.0f;
// a ray still turning around the throat after this many steps is dropped
static const int MAX_STEPS = 2000;

WormholePath::WormholePath(const vec3f& first, const vec3f& second, float radius) :
    _first(first), _second(second), _radius(radius)
{
}

// half a turn around the vertical axis
static vec3f turned(const vec3f& v)
{
    vec3f result(v);
    result[0] = -v[0];
    result[2] = -v[2];
    return result;
}

RayPath::End WormholePath::follow(const Accelerator& scene, Ray3f& ray, const Range& rng,
    HitRecord& rec) const
{
    const float b_squared = _radius * _radius;
    vec3f p = ray.getOrigin();
    vec3f v = ray.getDirection(); // as seen by someone at rest at p
    float min_t = rng.min; // to leave the surface the ray starts on

    for (int step = 0; step < MAX_STEPS; ++step)
    {
        const vec3f from_first = p - _first;
        const vec3f from_second = p - _second;
        const bool near_first = from_first.lengthSquared() <= from_second.lengthSquared();
        const vec3f& x = near_first ? from_first : from_second;
        const float r = x.length();

        if (r > FAR_AWAY * _radius && rt::dot(from_first, v) > 0 && rt::dot(from_second, v) > 0)
        {
            ray = Ray3f(p, v);
            return scene.closest(ray, Range(min_t, rng.max), rec) ? HIT : ESCAPED;
        }

        // the plane of the ray: n away from the mouth, t along the turn
        const vec3f n = x / r;
        const float outwards = rt::dot(v, n);
        vec3f t = v - n * outwards;
        const float across = t.length();
        if (across > 0)
            t /= across;
        const float h = r * across;

        // one midpoint step of the geodesic
        const float ds = STEP * r;
        const float l = std::sqrt(std::max(0.0f, r * r - b_squared));
        const float pull = h * h * l / ((l * l + b_squared) * (l * l + b_squared));
        const float mid_l = l + outwards * ds / 2;
        const float mid_speed = outwards + pull * ds / 2;
        const float mid_r_squared = mid_l * mid_l + b_squared;
        float next_l = l + mid_speed * ds;
        float next_speed = outwards
            + h * h * mid_l / (mid_r_squared * mid_r_squared) * ds;
        const float turn = h * ds / mid_r_squared;
        const vec3f next_n = n * std::cos(turn) + t * std::sin(turn);
        const vec3f next_t = t * std::cos(turn) - n * std::sin(turn);

        const bool through = next_l < 0;
        const vec3f center = near_first ? _first : _second;
        // on this side the piece ends at the throat when the ray goes through
        const float end_r = through ? _radius : std::sqrt(next_l * next_l + b_squared);
        const vec3f end = center + next_n * end_r;
        const vec3f segment = end - p;
        if (segment.lengthSquared() > 0)
        {
            const Ray3f piece(p, segment);
            if (scene.closest(piece, Range(min_t, segment.length()), rec))
            {
                ray = piece;
                return HIT;
            }
        }

        if (through)
        {
            next_l = -next_l;
            next_speed = -next_speed;
            const float next_r = std::sqrt(next_l * next_l + b_squared);
            const vec3f out_n = turned(next_n);
            p = (near_first ? _second : _first) + out_n * next_r;
            v = out_n * next_speed + turned(next_t) * (h / next_r);
        }
        else
        {
            p = end;
            v = next_n * next_speed + next_t * (h / end_r);
        }
        v = v.normalize();
        min_t = 0;
    }
    return CAPTURED;
}

bool WormholePath::hides(const Ray3f& ray, float max_dist) const
{
    const vec3f* const mouths[2] = { &_first, &_second };
    for (int i = 0; i < 2; ++i)
    {
        const float closest = std::max(0.0f,
            std::min(max_dist, rt::dot(*mouths[i] - ray.getOrigin(), ray.getDirection())));
        if ((ray.getPointAt(closest) - *mouths[i]).lengthSquared() < _radius * _radius)
            return true;
    }
    return false;
}
