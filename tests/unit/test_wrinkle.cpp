#include "test.hpp"

TEST(wrinkled_normal_stays_on_the_visible_side)
{
    const vec3f normal = vec(0, 1, 0);
    const vec3f direction = vec(1, -0.05f, 0).normalize(); // grazing
    int bad = 0;

    for (int i = 0; i < 500; ++i)
    {
        vec3f noise = vec3d_noise(vec(i * 0.37f, i * 0.11f, i * 0.53f));
        vec3f n = perturb_normal(direction, normal, noise * 0.8f);
        vec3f reflected = direction - n * (2 * rt::dot(direction, n));
        if (rt::dot(n, direction) > 0 || rt::dot(reflected, normal) < 0)
            ++bad;
    }
    CHECK(bad == 0);
}
