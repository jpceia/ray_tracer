// Straight and bent light
#include <cmath>
#include <list>
#include <memory>
#include <stdexcept>
#include "test.hpp"
#include "accel/create_accelerator.hpp"
#include "raypath/SchwarzschildPath.hpp"

static std::vector<BlackHole> one_hole(float radius)
{
    BlackHole hole;
    hole.center = vec(0, 0, 0);
    hole.radius = radius;
    return std::vector<BlackHole>(1, hole);
}

// a hole of radius 1 at the origin in an empty scene, and a ray coming from far
// away along z which would pass at distance b
static RayPath::End pass_by(float b, float& bend)
{
    const std::auto_ptr<Accelerator> empty(create_accelerator("linear"));
    empty->build(std::list<AHittable*>());
    const SchwarzschildPath path(one_hole(1));
    Ray3f ray(vec(b, 0, -200), vec(0, 0, 1));
    HitRecord rec;
    const RayPath::End end = path.follow(*empty, ray, Range(1e-4f, 1e6f), rec);
    bend = std::atan2(-ray.getDirection()[0], ray.getDirection()[2]);
    return end;
}

TEST(light_bends_towards_the_hole_as_in_general_relativity)
{
    float bend;
    CHECK(pass_by(10, bend) == RayPath::ESCAPED);
    // 2 r/b + 15 pi/16 (r/b)^2 + 16/3 (r/b)^3
    CHECK_NEAR(bend, 0.235f, 0.005f);
}

TEST(rays_closer_than_the_critical_distance_are_captured)
{
    float bend;
    // the critical distance is 3 sqrt(3) / 2 = 2.598 radii
    CHECK(pass_by(2.5f, bend) == RayPath::CAPTURED);
    CHECK(pass_by(2.7f, bend) == RayPath::ESCAPED);
    CHECK(bend > 1.5f);
}

TEST(a_weak_hole_bends_light_all_the_way)
{
    const std::auto_ptr<Accelerator> empty(create_accelerator("linear"));
    empty->build(std::list<AHittable*>());
    const SchwarzschildPath path(one_hole(0.001f));
    Ray3f ray(vec(0.3f, 0, -20), vec(0, 0, 1));
    HitRecord rec;
    CHECK(path.follow(*empty, ray, Range(1e-4f, 1e6f), rec) == RayPath::ESCAPED);
    // 2 r/b
    CHECK_NEAR(std::atan2(-ray.getDirection()[0], ray.getDirection()[2]), 0.00667f, 0.0003f);
}

TEST(the_horizon_blocks_straight_shadow_rays)
{
    const SchwarzschildPath path(one_hole(1));
    const Ray3f through(vec(0, 0, -5), vec(0, 0, 1));
    const Ray3f aside(vec(2, 0, -5), vec(0, 0, 1));
    CHECK(path.hides(through, 10));
    CHECK(!path.hides(through, 3)); // the light is before the hole
    CHECK(!path.hides(aside, 10));
}

static std::string room(const char* hole)
{
    return std::string("{\"ambient\": {\"ratio\": 1, \"color\": \"white\"},") + hole
        + "\"cameras\": [{\"position\": [0,0,-10], \"direction\": [0,0,1], \"fov\": 60}],"
        "\"objects\": [{\"type\": \"plane\", \"point\": [0,0,5], \"normal\": [0,0,-1],"
        "\"material\": {\"color\": \"white\", \"ambient\": 1}}]}";
}

TEST(a_black_hole_in_the_scene_is_dark)
{
    const std::auto_ptr<Scenario> plain(make_scene(room(""), scenario_args(32, 32)));
    const std::auto_ptr<Scenario> holed(make_scene(
        room("\"black_holes\": [{\"center\": [0,0,0], \"radius\": 1}],"), scenario_args(32, 32)));
    plain->prepare();
    holed->prepare();
    CHECK(plain->raytrace_pixel(16, 16, 1).lengthSquared() > 0.5f);
    CHECK_NEAR(holed->raytrace_pixel(16, 16, 1).lengthSquared(), 0.0f, 1e-10f);
}

TEST(holes_on_both_sides_cancel_each_other)
{
    const std::auto_ptr<Accelerator> empty(create_accelerator("linear"));
    empty->build(std::list<AHittable*>());
    std::vector<BlackHole> holes = one_hole(1);
    holes.push_back(holes[0]);
    holes[0].center = vec(-10, 0, 0);
    holes[1].center = vec(10, 0, 0);
    const SchwarzschildPath path(holes);
    Ray3f ray(vec(0, 0, -200), vec(0, 0, 1));
    HitRecord rec;
    CHECK(path.follow(*empty, ray, Range(1e-4f, 1e6f), rec) == RayPath::ESCAPED);
    CHECK_NEAR(ray.getDirection()[0], 0.0f, 1e-4f);
    CHECK(path.hides(Ray3f(vec(10, 0, -5), vec(0, 0, 1)), 10)); // by the second one
}

TEST(a_black_hole_needs_a_positive_radius)
{
    bool thrown = false;
    try { delete make_scene(room("\"black_holes\": [{\"center\": [0,0,0], \"radius\": 0}],"), scenario_args(8, 8)); }
    catch (const std::exception&) { thrown = true; }
    CHECK(thrown);
}
