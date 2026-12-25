#include "test.hpp"

TEST(distant_sphere_does_not_shadow_itself)
{
    SphereArgs args;
    args.center = vec(0, 0, 200);
    args.radius = 1;
    Sphere sphere(args);
    const Range range(1e-3, 1e10);
    const vec3f light = vec(50, 80, -100);
    int lit = 0;
    int shadowed = 0;

    for (int i = -40; i <= 40; ++i)
        for (int j = -40; j <= 40; ++j)
        {
            HitRecord rec;
            Ray3f primary(vec(0, 0, 0), vec(i * 0.000123f, j * 0.000123f, 1));
            if (!sphere.hit(primary, range, rec))
                continue;
            Ray3f to_light(rec.p, light - rec.p);
            if (rt::dot(to_light.getDirection(), rec.normal) < 0.05f)
                continue;
            HitRecord self;
            ++lit;
            if (sphere.hit(to_light, range, self))
                ++shadowed;
        }
    CHECK(lit > 500);
    CHECK(shadowed == 0);
}
