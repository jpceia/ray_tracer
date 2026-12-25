// Intersections and normals, including the bugs fixed by the previous review
#include "test.hpp"
#include "Referencial.hpp"

static const Range RANGE(1e-3, 1e10);

static Ray3f ray(const vec3f& origin, const vec3f& direction)
{
    return Ray3f(origin, direction);
}

TEST(sphere_hit_from_outside_and_inside)
{
    SphereArgs args;
    args.center = vec(0, 0, 5);
    args.radius = 1;
    Sphere sphere(args);
    HitRecord rec;

    CHECK(sphere.hit(ray(vec(0, 0, 0), vec(0, 0, 1)), RANGE, rec));
    CHECK_NEAR(rec.t, 4.0f, 1e-4f);
    CHECK_NEAR(rec.normal[2], -1.0f, 1e-4f);
    CHECK(sphere.hit(ray(vec(0, 0, 5), vec(0, 0, 1)), RANGE, rec));
    CHECK_NEAR(rec.t, 1.0f, 1e-4f);
    CHECK(!sphere.hit(ray(vec(0, 2, 0), vec(0, 0, 1)), RANGE, rec));
}

TEST(disk_normal_is_unit_length)
{
    DiskArgs args;
    args.center = vec(0, 0, 3);
    args.normal = vec(0, 0, -5);
    args.radius = 1;
    Disk disk(args);
    HitRecord rec;

    CHECK(disk.hit(ray(vec(0, 0, 0), vec(0, 0, 1)), RANGE, rec));
    CHECK_NEAR(rec.normal.length(), 1.0f, 1e-5f);
    CHECK(!disk.hit(ray(vec(1.5f, 0, 0), vec(0, 0, 1)), RANGE, rec));
}

TEST(triangle_with_skewed_edges)
{
    TriangleArgs args;
    args.vertex[0] = vec(-3, 0, 0);
    args.vertex[1] = vec(3, 0, 0);
    args.vertex[2] = vec(0, 5, 0);
    Triangle triangle(args);
    HitRecord rec;

    CHECK(triangle.hit(ray(vec(0, 4.5f, -1), vec(0, 0, 1)), RANGE, rec));
    CHECK(triangle.hit(ray(vec(2.5f, 0.2f, -1), vec(0, 0, 1)), RANGE, rec));
    CHECK(!triangle.hit(ray(vec(2, 3, -1), vec(0, 0, 1)), RANGE, rec));
}

TEST(parallelogram_with_skewed_edges)
{
    ParallelogramArgs args;
    args.vertex[0] = vec(0, 0, 0);
    args.vertex[1] = vec(4, 0, 0);
    args.vertex[2] = vec(2, 2, 0);
    Parallelogram pa(args);
    HitRecord rec;

    CHECK(pa.hit(ray(vec(5, 1.9f, -1), vec(0, 0, 1)), RANGE, rec));
    CHECK(!pa.hit(ray(vec(0.2f, 1.5f, -1), vec(0, 0, 1)), RANGE, rec));
}

TEST(cylinder_side_hit_and_height_limit)
{
    CylinderArgs args;
    args.base = vec(0, 0, 5);
    args.direction = vec(0, 1, 0);
    args.radius = 1;
    args.height = 2;
    Cylinder cylinder(args);
    HitRecord rec;

    CHECK(cylinder.hit(ray(vec(0, 1, 0), vec(0, 0, 1)), RANGE, rec));
    CHECK_NEAR(rec.t, 4.0f, 1e-4f);
    CHECK_NEAR(rec.normal[2], -1.0f, 1e-4f);
    CHECK(!cylinder.hit(ray(vec(0, 3, 0), vec(0, 0, 1)), RANGE, rec));
}

TEST(cone_normal_is_perpendicular_to_the_side)
{
    ConeArgs args;
    args.base = vec(0, 0, 5);
    args.direction = vec(0, 1, 0);
    args.radius = 1;
    args.height = 2;
    Cone cone(args);
    HitRecord rec;

    CHECK(cone.hit(ray(vec(0, 0.5f, 0), vec(0, 0, 1)), RANGE, rec));
    CHECK_NEAR(rec.t, 4.25f, 1e-4f);
    // the side goes from the rim (radius 1) to the apex, 2 units higher
    CHECK_NEAR(rec.normal[2], -2 / std::sqrt(5.0f), 1e-4f);
    CHECK_NEAR(rec.normal[1], 1 / std::sqrt(5.0f), 1e-4f);
}

TEST(cone_steep_ray_hits_the_closest_side)
{
    ConeArgs args;
    args.base = vec(0, 0, 0);
    args.direction = vec(0, 1, 0);
    args.radius = 4;
    args.height = 2;
    Cone cone(args);
    HitRecord rec;

    CHECK(cone.hit(ray(vec(1, 10, 0), vec(0, -1, 0)), RANGE, rec));
    CHECK_NEAR(rec.t, 8.5f, 1e-4f);
}

TEST(camera_basis_is_orthonormal)
{
    const vec3f forwards[] = { vec(0, -1, 0), vec(0, 1, 0), vec(0, -0.9f, 1) };

    for (std::size_t i = 0; i < 3; ++i)
    {
        ReferencialArgs args;
        args.forward = forwards[i];
        Referencial ref(args);
        CHECK_NEAR(ref.getRight().length(), 1.0f, 1e-5f);
        CHECK_NEAR(ref.getUp().length(), 1.0f, 1e-5f);
        CHECK_NEAR(ref.getRight().dot(ref.getForward()), 0.0f, 1e-5f);
        CHECK_NEAR(ref.getUp().dot(ref.getForward()), 0.0f, 1e-5f);
    }
}

TEST(parser_accepts_blank_lines_and_comments)
{
    CHECK(parses(""));
    CHECK(parses("   \r"));
    CHECK(parses("#no space"));
    CHECK(parses("l 0,5,0 0.5"));
    CHECK(parses("sp 0,0,0 1 255,0,0"));
    CHECK(parses("sp 0, 0, 0 1 255,0,0 1 1 0 0 0 0.1\r"));
    CHECK(!parses("xx 1,2,3"));
}
