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

float WormholePath::_along(float r) const
{
    return std::sqrt(std::max(0.0f, r * r - _radius * _radius));
}

vec3f WormholePath::_turning(const vec3f& p, const vec3f& v) const
{
    const vec3f* const mouths[2] = { &_first, &_second };
    vec3f total;

    for (int i = 0; i < 2; ++i)
    {
        const vec3f x = p - *mouths[i];
        const float r = std::max(x.length(), _radius);
        const vec3f n = x / r;
        total -= (n - v * rt::dot(v, n)) * ((r - _along(r)) / (r * r));
    }
    return total;
}

RayPath::End WormholePath::follow(const Accelerator& scene, Ray3f& ray, const Range& rng,
    HitRecord& rec) const
{
    vec3f p = ray.getOrigin();
    vec3f v = ray.getDirection(); // as seen by someone at rest at p
    float min_t = rng.min; // to leave the surface the ray starts on

    for (int step = 0; step < MAX_STEPS; ++step)
    {
        const vec3f from_first = p - _first;
        const vec3f from_second = p - _second;
        const bool near_first = from_first.lengthSquared() <= from_second.lengthSquared();
        const vec3f center = near_first ? _first : _second;
        const vec3f other = near_first ? _second : _first;
        const vec3f x = p - center;
        const float r = std::max(x.length(), _radius);

        if (r > FAR_AWAY * _radius && rt::dot(from_first, v) > 0 && rt::dot(from_second, v) > 0)
        {
            ray = Ray3f(p, v);
            return scene.closest(ray, Range(min_t, rng.max), rec) ? HIT : ESCAPED;
        }

        // one midpoint step, in terms of l and of the direction n from the
        // nearest mouth, as the radius does not change at its throat
        const float ds = STEP * r;
        const vec3f n = x / x.length();
        const float l = _along(r);
        const float outwards = rt::dot(v, n);
        const float mid_l = l + outwards * ds / 2;
        const float mid_r = std::sqrt(mid_l * mid_l + _radius * _radius);
        const vec3f mid_n = (n + (v - n * outwards) * (ds / 2 / r)).normalize();
        const vec3f mid_v = (v + _turning(p, v) * (ds / 2)).normalize();
        const vec3f mid_p = center + mid_n * mid_r;

        const float mid_outwards = rt::dot(mid_v, mid_n);
        float next_l = l + mid_outwards * ds;
        const vec3f next_n = (n + (mid_v - mid_n * mid_outwards) * (ds / mid_r)).normalize();
        vec3f next_v = (v + _turning(mid_p, mid_v) * ds).normalize();

        // the other mouth shortens the way towards it too, only slightly
        const vec3f from_other = mid_p - other;
        const float other_r = std::max(from_other.length(), _radius);
        const vec3f other_n = from_other / from_other.length();
        const vec3f shift = other_n
            * (-ds * (1 - _along(other_r) / other_r) * rt::dot(mid_v, other_n));

        const bool through = next_l < 0;
        // on this side the piece ends at the throat when the ray goes through
        const vec3f end = through ? center + next_n * _radius
            : center + next_n * std::sqrt(next_l * next_l + _radius * _radius) + shift;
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
            next_v -= next_n * (2 * rt::dot(next_v, next_n)); // now away from the mouth
            p = other + turned(next_n) * std::sqrt(next_l * next_l + _radius * _radius);
            v = turned(next_v);
        }
        else
        {
            p = end;
            v = next_v;
        }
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
