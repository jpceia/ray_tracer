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
#include "profile/Profiler.hpp"
#include "miniRT.hpp"
#include "antialias/GradientEdges.hpp"
#include "task/EdgeRowTask.hpp"
#include "accel/create_accelerator.hpp"
#include "task/WorkManager.hpp"
#include "task/DrawRowTask.hpp"
#include "task/SurfaceTasks.hpp"
#include "texture/ImageTexture.hpp"
#include "relief/create_relief.hpp"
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
    _relief_override = args.relief;
    _accelerator = create_accelerator(DEFAULT_ACCELERATOR);
    _edges = new GradientEdges(1e-4f);
    _prepared = false;
}

// Destructor
Scenario::~Scenario()
{
    for (std::list<AHittable*>::iterator it = _hittables.begin();
        it != _hittables.end(); ++it)
        delete *it;
    delete _accelerator;
    delete _edges;
    for (std::size_t i = 0; i < _reliefs.size(); ++i)
        delete _reliefs[i];
    for (std::map<std::string, Texture*>::iterator it = _textures.begin(); it != _textures.end(); ++it)
        delete it->second;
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

void Scenario::addCamera(const std::string& name, const Camera& camera)
{
    static const char ALLOWED[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_";
    NamedCamera added;

    added.name = name;
    added.camera = camera;
    if (name.empty())
    {
        std::stringstream generated;
        generated << "camera" << _cameras.size() + 1;
        added.name = generated.str();
    }
    require(added.name.find_first_not_of(ALLOWED) == std::string::npos,
        "A camera name may only have letters, digits, '-' and '_'");
    for (std::size_t i = 0; i < _cameras.size(); ++i)
        require(_cameras[i].name != added.name, "Two cameras have the same name");
    if (_cameras.empty())
        _camera = camera;
    _cameras.push_back(added);
}

// image.bmp and "side" give image_side.bmp
static std::string camera_file(const std::string& fname, const std::string& camera)
{
    std::string::size_type dot = fname.find_last_of('.');
    std::string::size_type slash = fname.find_last_of('/');

    if (dot == std::string::npos || (slash != std::string::npos && dot < slash))
        dot = fname.size();
    return fname.substr(0, dot) + "_" + camera + fname.substr(dot);
}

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

void Scenario::setAccelerator(Accelerator* accelerator)
{
    delete _accelerator;
    _accelerator = accelerator;
    _prepared = false;
}

const Texture* Scenario::loadTexture(const std::string& file)
{
    std::map<std::string, Texture*>::const_iterator it = _textures.find(file);

    if (it != _textures.end())
        return it->second;
    Texture* texture = new ImageTexture(file);
    _textures[file] = texture;
    return texture;
}

const Relief* Scenario::addRelief(const std::string& technique, const std::string& file,
    float scale, float depth)
{
    const Texture* heights = loadTexture(file);
    const std::string& used = _relief_override.empty() ? technique : _relief_override;

    if (used == "off")
        return NULL;
    _reliefs.reserve(_reliefs.size() + 1); // so that push_back cannot fail
    Relief* relief = create_relief(used, *heights, scale, depth);
    require(relief != NULL, "The relief technique must be one of " RELIEF_NAMES);
    _reliefs.push_back(relief);
    return relief;
}

void Scenario::prepare()
{
    if (_prepared) // the shapes did not change: keep what was built
        return;
    _accelerator->build(_hittables);
    _prepared = true;
}

void Scenario::setPixel(int i, int j, const vec3f& color)
{
    _buf[i * _width + j] = color;
}

const vec3f& Scenario::getPixel(int i, int j) const
{
    return _buf[i * _width + j];
}

// true if any corner of a block shows a texture or relief, directly or in a mirror
static bool uses_texture(const SurfaceSample* const* corner)
{
    for (int k = 0; k < 4; ++k)
    {
        if (corner[k]->textured_reflection)
            return true;
        if (corner[k]->object)
        {
            const Material mat = corner[k]->object->getMaterial();
            if (mat.texture || mat.relief)
                return true;
        }
    }
    return false;
}

// true if the pixels between the corners can be shaded from their light
static bool similar_surfaces(const SurfaceSample* const* corner, float tolerance)
{
    const AHittable* object = corner[0]->object;

    // rough surfaces and relief change the light from one pixel to the next
    if (object == NULL || object->getMaterial().wrinkle > 1e-5 || object->getMaterial().relief)
        return false;
    for (int k = 0; k < 4; ++k)
        if (corner[k]->object != object || corner[k]->textured_reflection
                || (corner[k]->light - corner[0]->light).lengthSquared() > tolerance
                || (corner[k]->reflection - corner[0]->reflection).lengthSquared() > tolerance)
            return false;
    return true;
}

void Scenario::fill_row(int i, int N, const SurfaceSample* surfaces)
{
    const float epsilon = 1e-4;
    const int grid_width = (_width - 1) / N + 1;
    const int i0 = (i / N) * N;
    const int i1 = i0 + N;
    // the last blocks have no sample beyond them: reuse the last one
    const int i2 = std::min(i1, ((_height - 1) / N) * N);

    for (int j = 0; j < _width; ++j)
    {
        const int j0 = (j / N) * N;
        const int j1 = j0 + N;
        const int j2 = std::min(j1, ((_width - 1) / N) * N);

        // samples are only read: other rows use them at the same time
        if (i == i0 && j == j0)
            continue;
        if (surfaces)
        {
            const SurfaceSample* corner[4] = {
                &surfaces[i0 / N * grid_width + j0 / N], &surfaces[i0 / N * grid_width + j2 / N],
                &surfaces[i2 / N * grid_width + j0 / N], &surfaces[i2 / N * grid_width + j2 / N]
            };
            if (uses_texture(corner))
            {
                // interpolate the light, not the colour
                SurfaceSample sample;
                vec3f color;
                bool shaded = similar_surfaces(corner, epsilon);
                if (shaded)
                {
                    const float weight[4] = {
                        static_cast<float>((i1 - i) * (j1 - j)) / (N * N),
                        static_cast<float>((i1 - i) * (j - j0)) / (N * N),
                        static_cast<float>((i - i0) * (j1 - j)) / (N * N),
                        static_cast<float>((i - i0) * (j - j0)) / (N * N)
                    };
                    sample.object = corner[0]->object;
                    for (int k = 0; k < 4; ++k)
                    {
                        sample.light += corner[k]->light * weight[k];
                        sample.reflection += corner[k]->reflection * weight[k];
                    }
                    shaded = shade_surface(i, j, sample, color);
                }
                if (shaded)
                    profile::count<profile::SHADED_PIXELS>();
                else
                    profile::count<profile::TRACED_PIXELS>();
                setPixel(i, j, shaded ? color : raytrace_pixel(i, j, 1));
                continue;
            }
        }

        const vec3f c0 = getPixel(i0, j0);
        const vec3f c1 = getPixel(i0, j2);
        const vec3f c2 = getPixel(i2, j0);
        const vec3f c3 = getPixel(i2, j2);

        // largest colour difference along the four edges of the block
        const float grad = std::max(
            std::max((c0 - c1).lengthSquared(), (c2 - c3).lengthSquared()),
            std::max((c0 - c2).lengthSquared(), (c1 - c3).lengthSquared()));
        if (grad > epsilon) // recalculate
        {
            profile::count<profile::TRACED_PIXELS>();
            setPixel(i, j, raytrace_pixel(i, j, 1));
        }
        else // interpolate
        {
            profile::count<profile::INTERPOLATED_PIXELS>();
            vec3f color;
            color += c0 * (i1 - i) * (j1 - j);
            color += c1 * (i1 - i) * (j - j0);
            color += c2 * (i - i0) * (j1 - j);
            color += c3 * (i - i0) * (j - j0);
            color /= (N * N);
            setPixel(i, j, color);
        }
    }
}

void Scenario::draw(const std::string& fname)
{
    if (_cameras.size() <= 1)
        return _render(fname);
    for (std::size_t i = 0; i < _cameras.size(); ++i)
    {
        _camera = _cameras[i].camera;
        const std::string file = camera_file(fname, _cameras[i].name);
        _render(file); // the accelerator is built by the first one only
        std::cout << file << std::endl;
    }
    _camera = _cameras[0].camera;
}

void Scenario::_render(const std::string& fname)
{
    // open the output first, so that a bad path fails before the rendering
    std::ofstream file(fname.c_str(), std::ios::out | std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error("Could not open file: " + fname);

    {
        profile::Phase phase(profile::PREPARE);
        prepare(); // before the threads start: they only read the accelerator
    }

    WorkManager manager(_threads);

    int N = 2 * 2;

    // Draw thumbnail ( skipping N pixels for each step )
    std::vector<int> columns;
    for (int j = 0; j < _width; j += N)
        columns.push_back(j);
    // with textures, also keep what each of these samples is made of
    const bool textured = !_textures.empty();
    const int grid_width = static_cast<int>(columns.size());
    std::vector<SurfaceSample> surfaces(textured ? grid_width * ((_height - 1) / N + 1) : 0);
    {
        profile::Phase phase(profile::SAMPLES);
        for (int i = 0; i < _height; i += N)
            if (textured)
                manager.push_task(new TraceSurfaceTask(*this, i, columns, &surfaces[i / N * grid_width]));
            else
                manager.push_task(new DrawRowTask(*this, i, columns, 1));
        manager.push_task(NULL);
        manager.init();
        manager.wait();
        manager.reset();
    }

    const SurfaceSample* samples = textured ? &surfaces[0] : NULL;
    // Draw full image
    {
        profile::Phase phase(profile::FILL);
        for (int i = 0; i < _height; ++i)
            manager.push_task(new FillRowTask(*this, i, N, samples));
        manager.push_task(NULL);
        manager.init();
        manager.wait();
        manager.reset();
    }

    // Find the pixels to anti-alias. All rows first: it reads the neighbours,
    // which the anti-aliasing changes
    std::vector<std::vector<int> > edges(_height);
    {
        profile::Phase phase(profile::EDGES);
        for (int i = 0; i < _height; ++i)
            manager.push_task(new EdgeRowTask(*_edges, _buf, _width, _height, i, edges[i]));
        manager.push_task(NULL);
        manager.init();
        manager.wait();
        manager.reset();
    }

    // Draw anti-aliased image
    {
        profile::Phase phase(profile::ANTIALIAS);
        for (int i = 0; i < _height; ++i)
            if (!edges[i].empty())
                manager.push_task(new DrawRowTask(*this, i, edges[i], _antialias));
        manager.push_task(NULL);
        manager.init();
        manager.wait();
    }

    {
        profile::Phase phase(profile::WRITE);
        write_bmp(file, _width, _height, _buf);
        file.close();
    }
    if (file.fail())
        throw std::runtime_error("Could not write file: " + fname);
}

Ray3f    Scenario::_primary_ray(float a, float b) const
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
    return Ray3f(_camera.getPosition(), v);
}

vec3f    Scenario::_albedo(const AHittable& object, const vec3f& p) const
{
    const Material mat = object.getMaterial();

    if (mat.texture == NULL)
        return mat.color;
    float u, v;
    object.surface_uv(p, mat.texture_scale, u, v);
    return rt::elementwise_product(mat.color, mat.texture->sample(u, v));
}

vec3f    Scenario::trace_surface(int i, int j, SurfaceSample& sample) const
{
    sample = SurfaceSample();
    profile::count<profile::PRIMARY_RAYS>();
    vec3f color = _raytrace_single(_primary_ray(j + 0.5f, i + 0.5f), _reflections, &sample, 0);
    for (std::size_t c = 0; c < 3; ++c)
        color[c] = clamp_unit(color[c]);
    return color;
}

bool    Scenario::shade_surface(int i, int j, const SurfaceSample& sample, vec3f& color) const
{
    HitRecord rec;

    if (!sample.object->hit(_primary_ray(j + 0.5f, i + 0.5f), _rng, rec))
        return false;
    color = rt::elementwise_product(_albedo(*sample.object, rec.p), sample.light) + sample.reflection;
    for (std::size_t c = 0; c < 3; ++c)
        color[c] = clamp_unit(color[c]);
    return true;
}

vec3f    Scenario::raytrace_pixel(int i, int j, int antialias) const
{
    vec3f    color;
    float a, b;

    if (!_prepared)
        throw std::logic_error("Scenario::prepare() must be called before tracing");

    antialias = antialias ? antialias : _antialias;
    profile::count<profile::PRIMARY_RAYS>(antialias * antialias);
    for (int k = 0; k < antialias; ++k)
    {
        a = (float)j + ((0.5 + k) / antialias);
        for (int l = 0; l < antialias; ++l)
        {
            b = (float)i + ((0.5 + l) / antialias);
            // clamp each sample: otherwise over-exposed areas keep jagged edges
            vec3f sample = _raytrace_single(_primary_ray(a, b), _reflections, NULL, 0);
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

vec3f   Scenario::_reflection_contribution(const HitRecord& rec, int n_reflections,
    SurfaceSample* sample, int level) const
{
    const Material& mat = rec.hittable->getMaterial();
    profile::count<profile::REFLECTION_RAYS>();
    Ray3f ray(rec.p, rec.reflected);
    vec3f color_shadow = _raytrace_single(ray, n_reflections - 1, sample, level + 1);
    return (color_shadow * mat.mirror);
}

vec3f    Scenario::_hit_color(const HitRecord& rec, int n_reflections,
    SurfaceSample* sample, int level) const
{
    const Material& mat = rec.hittable->getMaterial();
    vec3f light = _ambient_light.color * mat.ambient * _ambient_light.ratio;
    for (std::list<Light>::const_iterator it = _lights.begin(); it != _lights.end(); ++it)
        light += _hit_light_contribution(rec, *it);
    vec3f color = rt::elementwise_product(_albedo(*rec.hittable, rec.surface_point), light);
    vec3f reflection;
    if (n_reflections > 0 && mat.mirror > 1e-3)
    {
        reflection = _reflection_contribution(rec, n_reflections, sample, level);
        color += reflection;
    }
    if (sample && level == 0)
    {
        sample->object = rec.hittable;
        sample->light = light;
        sample->reflection = reflection;
    }
    else if (sample && (mat.texture || mat.relief))
        sample->textured_reflection = true;
    return (color);
}

// Shadow rays only need to know if anything is in the way, not what is closest
bool    Scenario::_is_occluded(const Ray3f &ray, float max_dist) const
{
    profile::count<profile::SHADOW_RAYS>();
    return _accelerator->occluded(ray, _rng, max_dist);
}

bool    Scenario::_raytrace_hit(const Ray3f &ray, const Range& rng, HitRecord& rec) const
{
    bool hit_anything = _accelerator->closest(ray, rng, rec);

    if (hit_anything)
    {
        const Material& mat = rec.hittable->getMaterial();
        rec.geometric_normal = rec.normal;
        if (rt::dot(ray.getDirection(), rec.geometric_normal) > 0)
            rec.geometric_normal *= -1;
        rec.normal = rec.geometric_normal;
        rec.surface_point = rec.p;
        if (mat.relief)
        {
            const ReliefPoint relief = mat.relief->apply(*rec.hittable, rec.p,
                rec.geometric_normal, vec3f(ray.getDirection()).normalize());
            rec.surface_point = relief.point;
            rec.normal = relief.normal;
        }
        if (mat.wrinkle > 1e-5)
            rec.normal = perturb_normal(ray.getDirection(), rec.normal,
                vec3d_noise(rec.p) * mat.wrinkle);
        rec.reflected = ray.reflected(rec.normal);
        // a tilted normal must not reflect into the surface
        const float below = rt::dot(rec.reflected, rec.geometric_normal);
        if (mat.relief && below < 0)
            rec.reflected -= rec.geometric_normal * (2 * below);
    }
    return (hit_anything);
}

vec3f    Scenario::_raytrace_single(const Ray3f& primary_ray, int n_reflections,
    SurfaceSample* sample, int level) const
{
    HitRecord    rec;

    if (_raytrace_hit(primary_ray, _rng, rec))
        return (_hit_color(rec, n_reflections, sample, level));
    return (_ambient_light.color);
}
