#ifndef ITEMS_HPP
# define ITEMS_HPP

# include "miniRT.hpp"
# include "Light.hpp"

// Checks the values of an item and creates it, or throws std::runtime_error.
// Scene readers build everything through these functions.

void check_colour(const vec3f& rgb);
void check_material(const Material& material);

AmbientLight make_ambient_light(const AmbientLight& light);
Camera make_camera(const CameraArgs& args);
Light make_light(const LightArgs& args);

AHittable* make_sphere(const SphereArgs& args);
AHittable* make_plane(PlaneArgs args);
AHittable* make_cylinder(CylinderArgs args);
AHittable* make_cone(ConeArgs args);
AHittable* make_disk(const DiskArgs& args);
AHittable* make_triangle(const TriangleArgs& args);
AHittable* make_parallelogram(const ParallelogramArgs& args);

#endif
