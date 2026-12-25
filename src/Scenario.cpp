/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Scenario.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/19 01:09:27 by jpceia            #+#    #+#             */
/*   Updated: 2022/03/20 12:41:35 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Scenario.hpp"
#include "miniRT.hpp"
#include "gradient.hpp"
#include "task/WorkManager.hpp"
#include "task/DrawRowTask.hpp"
#include <vector>
#include <fstream>
#include <stdexcept>
#include <algorithm>

float convert_scale(float x, float view_size, float screen_size)
{
    return (view_size * (x / screen_size - 0.5));
}


// Rough surfaces: tilts a normal that faces the incoming ray, falling back to the
// original one if the ray would then hit the back side or be reflected inwards
vec3f perturb_normal(const vec3f& direction, const vec3f& normal, const vec3f& offset)
{
    vec3f tilted = (normal + offset).normalize();
    float incidence = rt::dot(direction, tilted);
    vec3f reflected = direction - tilted * (2 * incidence);

    if (incidence >= 0 || rt::dot(tilted, normal) <= 0 || rt::dot(reflected, normal) <= 0)
        return normal;
    return tilted;
}

Scenario::Scenario(const Scenario& rhs)
{
    (void)rhs;
} // set copy

Scenario& Scenario::operator=(const Scenario& rhs)
{
    (void)rhs;
    return *this;
}

Scenario::Scenario(const ScenarioArgs& args) :
    _width(args.width),
    _height(args.height),
    _antialias(args.n_antialias),
    _reflections(args.n_reflections),
    _threads(args.n_threads),
    _buf(new vec3f[args.width * args.height]),
    _rng(Range(1e-3, 1e10))
{
    _prepared = false;
}

// Destructor
Scenario::~Scenario()
{
    for (std::list<AHittable*>::iterator it = _hittables.begin();
        it != _hittables.end(); ++it)
        delete *it;
    delete[] _buf;
}

// ----------------------------------------------------------------------------
//                                  Getters
// ----------------------------------------------------------------------------

int Scenario::getWidth() const
{
    return _width;
}

int Scenario::getHeight() const
{
    return _height;
}

const AmbientLight& Scenario::getAmbientLight() const
{
    return _ambient_light;
}

vec3f Scenario::getCameraPosition() const
{
    return _camera.getPosition();
}

const std::list<AHittable*>& Scenario::getHittables() const
{
    return _hittables;
}

const std::list<Light>& Scenario::getLights() const
{
    return _lights;
}

// get buffer
vec3f* Scenario::getPixels() const
{
    return _buf;
}

// ----------------------------------------------------------------------------
//                                  Setters
// ----------------------------------------------------------------------------
void Scenario::setAmbientLight(const AmbientLight& ambient_light)
{
    _ambient_light = ambient_light;
}

void Scenario::setCamera(const Camera& camera) { _camera = camera; }

void Scenario::addLight(const Light& light)
{
    _lights.push_back(light);
}

void Scenario::addHittable(AHittable* hittable)
{
    if (hittable)
    {
        _hittables.push_back(hittable);
        _prepared = false;
    }
}

void Scenario::prepare()
{
    _bvh.build(_hittables);
    _prepared = true;
}

void Scenario::setPixel(int i, int j, const vec3f& color)
{
    _buf[i * _width + j] = color;
}

inline const vec3f& Scenario::getPixel(int i, int j) const
{
    return _buf[i * _width + j];
}

void Scenario::draw(const std::string& fname)
{
    // open the output first, so that a bad path fails before the rendering
    std::ofstream file(fname.c_str(), std::ios::out | std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error("Could not open file: " + fname);

    prepare(); // before the threads start: they only read the hierarchy

    WorkManager manager(_threads);

    int N = 2 * 2;
    float epsilon = 1e-4;

    // Draw thumbnail ( skipping N pixels for each step )
    std::vector<int> columns;
    for (int j = 0; j < _width; j += N)
        columns.push_back(j);
    for (int i = 0; i < _height; i += N)
        manager.push_task(new DrawRowTask(*this, i, columns, 1));
    manager.push_task(NULL);
    manager.init();
    manager.wait();
    manager.reset();

    // Draw full image
    for (int i = 0; i < _height; ++i)
    {
        columns.clear();
        for (int j = 0; j < _width; ++j)
        {
            int i0 = (i / N) * N;
            int i1 = i0 + N;
            int j0 = (j / N) * N;
            int j1 = j0 + N;
            
            // the last blocks have no sample beyond them: reuse the last one
            int i2 = std::min(i1, ((_height - 1) / N) * N);
            int j2 = std::min(j1, ((_width - 1) / N) * N);

            vec3f c0 = this->getPixel(i0, j0);
            vec3f c1 = this->getPixel(i0, j2);
            vec3f c2 = this->getPixel(i2, j0);
            vec3f c3 = this->getPixel(i2, j2);
            
            // largest colour difference along the four edges of the block
            float grad = std::max(
                std::max((c0 - c1).lengthSquared(), (c2 - c3).lengthSquared()),
                std::max((c0 - c2).lengthSquared(), (c1 - c3).lengthSquared()));
            bool sampled = (i == i0 && j == j0);
            if (grad > epsilon && !sampled) // recalculate
                columns.push_back(j);
            else // interpolate
            {
                vec3f color;
                color += c0 * (i1 - i) * (j1 - j);
                color += c1 * (i1 - i) * (j - j0);
                color += c2 * (i - i0) * (j1 - j);
                color += c3 * (i - i0) * (j - j0);
                color /= (N * N);
                this->setPixel(i, j, color);
            }
        }
        if (!columns.empty())
            manager.push_task(new DrawRowTask(*this, i, columns, 1));
    }

    manager.push_task(NULL);
    manager.init();
    manager.wait();
    manager.reset();

    // Compute image absolute gradient
    std::vector<vec3f> grad_x(_width * _height);
    gradient_x(_buf, _width, _height, &grad_x[0]);
    std::vector<vec3f> grad_y(_width * _height);
    gradient_y(_buf, _width, _height, &grad_y[0]);
    std::vector<float> grad(_width * _height);
    for (int i = 0; i < _width * _height; ++i)
        grad[i] = grad_x[i].lengthSquared() + grad_y[i].lengthSquared();
    manager.reset();
    
    // Draw anti-aliased image
    for (int i = 0; i < _height; ++i)
    {
        columns.clear();
        for (int j = 0; j < _width; ++j)
            if (grad[i * _width + j] > epsilon)
                columns.push_back(j);
        if (!columns.empty())
            manager.push_task(new DrawRowTask(*this, i, columns, _antialias));
    }
    manager.push_task(NULL);
    manager.init();
    manager.wait();
    write_bmp(file, _width, _height, _buf);
    file.close();
    if (file.fail())
        throw std::runtime_error("Could not write file: " + fname);
}

vec3f    Scenario::_raytrace_pixel_contribution(float a, float b) const
{
    float view_width = _camera.getViewWidth();
    float view_height = _height * view_width / _width;
    float x = convert_scale(a, view_width, _width);
    float y = convert_scale(b, view_height, _height);
    vec3f e_x = _camera.getRight();
    vec3f e_y = _camera.getUp();
    vec3f e_z = _camera.getDirection();
    vec3f v;
    v[0] = e_x[0] * x + e_y[0] * y + e_z[0];
    v[1] = e_x[1] * x + e_y[1] * y + e_z[1];
    v[2] = e_x[2] * x + e_y[2] * y + e_z[2];
    Ray3f ray(_camera.getPosition(), v);
    return (_raytrace_single(ray, _reflections)); // last arg is reflection depth
}

vec3f    Scenario::raytrace_pixel(int i, int j, int antialias) const
{
    vec3f    color;
    float a, b;

    antialias = antialias ? antialias : _antialias;
    for (int k = 0; k < antialias; ++k)
    {
        a = (float)j + ((0.5 + k) / antialias);
        for (int l = 0; l < antialias; ++l)
        {
            b = (float)i + ((0.5 + l) / antialias);
            // clamp each sample: otherwise over-exposed areas keep jagged edges
            vec3f sample = _raytrace_pixel_contribution(a, b);
            for (std::size_t c = 0; c < 3; ++c)
                color[c] += clamp_unit(sample[c]);
        }
    }
    color /= (antialias * antialias);
    return color;
}


vec3f    Scenario::_hit_light_contribution(const HitRecord &rec, const Light& light) const
{
    const Material& mat = rec.hittable->getMaterial();
    Ray3f ray_to_light = Ray3f(rec.p, light.getPosition() - rec.p);
    float dist = (light.getPosition() - rec.p).length();
    // a light on the other side of the surface cannot reach the visible side
    if (rt::dot(ray_to_light.getDirection(), rec.geometric_normal) <= 0)
        return (vec3f());
    if (_is_occluded(ray_to_light, dist))
        return (vec3f());
    // Diffuse intensity
    float diffuse_intensity = rt::dot(ray_to_light.getDirection(), rec.normal) * mat.diffusion;
    diffuse_intensity = std::max(diffuse_intensity, 0.0f);
    // Specular intensity
    float specular_intensity = 0;
    if (mat.specular > 0)
    {
        specular_intensity = rt::dot(ray_to_light.getDirection(), rec.reflected);
        if (specular_intensity < 0)
            specular_intensity = 0;
        else
            specular_intensity = std::pow(specular_intensity, mat.shininess) * mat.specular;    
    }
    float light_intensity = light.getIntensity() * (diffuse_intensity + specular_intensity);
    return (light.getColor() * light_intensity);
}

vec3f   Scenario::_reflection_contribution(const HitRecord& rec, int n_reflections) const
{
    const Material& mat = rec.hittable->getMaterial();
    Ray3f ray(rec.p, rec.reflected);
    vec3f color_shadow = _raytrace_single(ray, n_reflections - 1);
    return (color_shadow * mat.mirror);
}

vec3f    Scenario::_hit_color(const HitRecord& rec, int n_reflections) const
{
    const Material& mat = rec.hittable->getMaterial();
    vec3f color_shadow = _ambient_light.color * mat.ambient * _ambient_light.ratio;
    for (std::list<Light>::const_iterator it = _lights.begin(); it != _lights.end(); ++it)
        color_shadow += _hit_light_contribution(rec, *it);
    color_shadow = rt::elementwise_product(mat.color, color_shadow);
    if (n_reflections > 0 && mat.mirror > 1e-3)
        color_shadow += _reflection_contribution(rec, n_reflections);
    return (color_shadow);
}

// Shadow rays only need to know if anything is in the way, not what is closest
bool    Scenario::_is_occluded(const Ray3f &ray, float max_dist) const
{
    if (_prepared)
        return _bvh.occluded(ray, _rng, max_dist);
    for (std::list<AHittable *>::const_iterator it = _hittables.begin(); it != _hittables.end(); ++it)
    {
        HitRecord hit_rec;
        if ((*it)->hit(ray, _rng, hit_rec) && hit_rec.t < max_dist)
            return (true);
    }
    return (false);
}

bool    Scenario::_raytrace_hit(const Ray3f &ray, const Range& rng, HitRecord& rec) const
{
    bool hit_anything = false;

    if (_prepared)
        hit_anything = _bvh.closest(ray, rng, rec);
    else
    for (std::list<AHittable *>::const_iterator it = _hittables.begin(); it != _hittables.end(); ++it)
    {
        HitRecord hit_rec;
        if ((*it)->hit(ray, rng, hit_rec))
        {
            if (!hit_anything || hit_rec.t < rec.t)
            {
                rec = hit_rec;
                rec.hittable = *it;
                hit_anything = true;    
            }
        }
    }
    if (hit_anything)
    {
        const Material& mat = rec.hittable->getMaterial();
        rec.geometric_normal = rec.normal;
        if (rt::dot(ray.getDirection(), rec.geometric_normal) > 0)
            rec.geometric_normal *= -1;
        rec.normal = rec.geometric_normal;
        if (mat.wrinkle > 1e-5)
            rec.normal = perturb_normal(ray.getDirection(), rec.geometric_normal,
                vec3d_noise(rec.p) * mat.wrinkle);
        rec.reflected = ray.reflected(rec.normal);
    }
    return (hit_anything);
}

vec3f    Scenario::_raytrace_single(const Ray3f& primary_ray, int n_reflections) const
{
    HitRecord    rec;

    if (_raytrace_hit(primary_ray, _rng, rec))
        return (_hit_color(rec, n_reflections));
    return (_ambient_light.color);
}
