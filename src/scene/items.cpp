#include "scene/items.hpp"

void require(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

static void require_area(const vec3f* vertex)
{
    require(rt::cross(vertex[1] - vertex[0], vertex[2] - vertex[0]).lengthSquared() > 0,
        "The vertices are aligned");
}

void check_colour(const vec3f& rgb)
{
    require(rgb[0] >= 0 && rgb[1] >= 0 && rgb[2] >= 0, "Negative colour");
}

void check_material(const Material& m)
{
    require(m.ambient >= 0 && m.diffusion >= 0 && m.specular >= 0 && m.shininess >= 0
        && m.mirror >= 0 && m.wrinkle >= 0, "Negative material value");
}

AmbientLight make_ambient_light(const AmbientLight& light)
{
    require(light.ratio >= 0, "Negative ambient ratio");
    return light;
}

Camera make_camera(const CameraArgs& args)
{
    require(args.ref.forward.lengthSquared() > 0, "The camera direction is zero");
    require(args.fov > 0 && args.fov < 180, "The field of view must be between 0 and 180");
    return Camera(args);
}

Light make_light(const LightArgs& args)
{
    require(args.intensity >= 0, "Negative light intensity");
    return Light(args);
}

AHittable* make_sphere(const SphereArgs& args)
{
    require(args.radius > 0, "The radius must be positive");
    return new Sphere(args);
}

AHittable* make_plane(PlaneArgs args)
{
    require(args.normal.lengthSquared() > 0, "The normal is zero");
    args.normal = args.normal.normalize();
    return new Plane(args);
}

AHittable* make_cylinder(CylinderArgs args)
{
    require(args.direction.lengthSquared() > 0, "The axis is zero");
    require(args.radius > 0 && args.height > 0, "Radius and height must be positive");
    args.direction = args.direction.normalize();
    return new Cylinder(args);
}

AHittable* make_cone(ConeArgs args)
{
    require(args.direction.lengthSquared() > 0, "The axis is zero");
    require(args.radius > 0 && args.height > 0, "Radius and height must be positive");
    args.direction = args.direction.normalize();
    return new Cone(args);
}

AHittable* make_disk(const DiskArgs& args)
{
    require(args.normal.lengthSquared() > 0, "The normal is zero");
    require(args.radius > 0, "The radius must be positive");
    return new Disk(args);
}

AHittable* make_triangle(const TriangleArgs& args)
{
    require_area(args.vertex);
    return new Triangle(args);
}

AHittable* make_parallelogram(const ParallelogramArgs& args)
{
    require_area(args.vertex);
    return new Parallelogram(args);
}
