#ifndef SURFACESAMPLE_HPP
# define SURFACESAMPLE_HPP

# include "Vector.hpp"

class AHittable;

// What a pixel is made of, kept apart from the texture: the colour is
// texture(point) * light + reflection. Light and reflection change slowly and can
// be interpolated; the texture is read at every pixel.
struct SurfaceSample
{
    const AHittable* object; // NULL for the background
    vec3f light;
    vec3f reflection;
    bool textured_reflection; // a texture is seen in a mirror

    SurfaceSample() : object(NULL), textured_reflection(false) {}
};

#endif
