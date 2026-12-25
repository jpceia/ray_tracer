// Bounding boxes must never discard a real hit
#include "test.hpp"
#include "hittable/BoundedHittable.hpp"

static const Range RANGE(1e-3, 1e10);

// shoots at a point of the surface from several sides
static bool reachable(const AHittable& shape, const vec3f& target)
{
    HitRecord rec;
    const vec3f offsets[] = { vec(7, 3, 2), vec(-5, 4, -6), vec(1, -8, 3), vec(-2, -3, 9) };
    int hits = 0;

    for (std::size_t i = 0; i < 4; ++i)
    {
        Ray3f ray(target + offsets[i], offsets[i] * -1);
        if (shape.hit(ray, RANGE, rec))
            ++hits;
    }
    return hits > 0;
}

TEST(planes_are_unbounded_and_shapes_are_bounded)
{
    CHECK(Plane(PlaneArgs()).bounds() == NULL);
    SphereArgs args;
    args.center = vec(1, 2, 3);
    args.radius = 2;
    Sphere sphere(args);
    CHECK(sphere.bounds() != NULL);
    CHECK_NEAR(sphere.bounds()->min[0], -1.0f, 1e-2f);
    CHECK_NEAR(sphere.bounds()->max[1], 4.0f, 1e-2f);
}

TEST(tilted_shapes_keep_their_extreme_points)
{
    // axis along (1,1,0): the rim points are far from the axis in x and y
    const float h = 0.70710678f;

    DiskArgs disk;
    disk.center = vec(0, 0, 5);
    disk.normal = vec(1, 1, 0);
    disk.radius = 2;
    CHECK(reachable(Disk(disk), vec(1.99f * h, -1.99f * h, 5)));

    CylinderArgs cylinder;
    cylinder.base = vec(0, 0, 5);
    cylinder.direction = vec(h, h, 0);
    cylinder.radius = 1;
    cylinder.height = 4;
    CHECK(reachable(Cylinder(cylinder), vec(3.99f * h + h, 3.99f * h - h, 5)));
    CHECK(reachable(Cylinder(cylinder), vec(0.01f * h - h, 0.01f * h + h, 5)));

    ConeArgs cone;
    cone.base = vec(0, 0, 5);
    cone.direction = vec(h, h, 0);
    cone.radius = 1;
    cone.height = 4;
    CHECK(reachable(Cone(cone), vec(0.01f * h - h * 0.99f, 0.01f * h + h * 0.99f, 5)));
    CHECK(reachable(Cone(cone), vec(3.9f * h, 3.9f * h, 5.02f)));
}

TEST(flat_shapes_on_an_axis_plane_are_still_hit)
{
    TriangleArgs args;
    args.vertex[0] = vec(0, 0, 4);
    args.vertex[1] = vec(2, 0, 4);
    args.vertex[2] = vec(0, 2, 4);
    Triangle triangle(args);
    HitRecord rec;

    CHECK(triangle.hit(Ray3f(vec(0.5f, 0.5f, 0), vec(0, 0, 1)), RANGE, rec));
    // direction with zero components, along the face of the box
    CHECK(triangle.hit(Ray3f(vec(0, 0.5f, 0), vec(0, 0, 1)), RANGE, rec));
}
