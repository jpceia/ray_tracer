/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Scenario.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/18 01:33:57 by jpceia            #+#    #+#             */
/*   Updated: 2022/03/14 12:53:00 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCENARIO_HPP
# define SCENARIO_HPP

# include <iostream>
# include <list>
# include <map>
# include <string>
# include <vector>
# include "hittable/AHittable.hpp"
# include "Light.hpp"
# include "Camera.hpp"
# include "accel/Accelerator.hpp"
# include "texture/Texture.hpp"
# include "relief/Relief.hpp"
# include "raypath/RayPath.hpp"
# include "texture/SurfaceSample.hpp"

struct AmbientLight
{
    vec3f	color;
    float   ratio; //intensity;

    AmbientLight() : color(), ratio(0) {}
};

struct ScenarioArgs
{
	int		width;
	int		height;
	int		n_reflections;
	int		n_antialias;
	int		n_threads;
    std::string relief; // empty: as the scene says; "off" or a technique
};

class Scenario
{
private:
    int _width;
    int _height;
    int _antialias;
    int _reflections;
    int _threads;
    AmbientLight _ambient_light;
    struct NamedCamera
    {
        std::string name;
        Camera camera;
    };

    Camera _camera; // the one rendering
    std::vector<NamedCamera> _cameras;
    std::list<Light> _lights;
    std::list<AHittable*> _hittables;
    Accelerator* _accelerator;
    RayPath* _path;
    bool _prepared; // the accelerator matches the list of shapes
    std::map<std::string, Texture*> _textures; // by file
    std::vector<Relief*> _reliefs;
    std::string _relief_override;
    vec3f *_buf;
    Range _rng;

    Scenario(const Scenario& rhs);
    Scenario& operator=(const Scenario& rhs);

    vec3f _hit_light_contribution(const HitRecord &rec, const Light& light) const;
    vec3f _reflection_contribution(const HitRecord& rec, int n_reflections,
        SurfaceSample* sample, int level) const;
    vec3f _hit_color(const HitRecord& rec, int n_reflections,
        SurfaceSample* sample, int level) const;
    vec3f _raytrace_single(const Ray3f& primary_ray, int n_reflections,
        SurfaceSample* sample, int level) const;
    Ray3f _primary_ray(float a, float b) const;
    vec3f _albedo(const AHittable& object, const vec3f& p) const;
    bool  _is_occluded(const Ray3f &ray, float max_dist) const;
    // follows the ray, which becomes its last piece, and completes rec on a hit
    RayPath::End _raytrace_hit(Ray3f &ray, HitRecord& rec) const;
    void  _render(const std::string& fname); // with the current camera
public:
    Scenario(const ScenarioArgs& args);
    // Destructor
    ~Scenario();

    vec3f raytrace_pixel(int i, int j, int antialias = 1) const;
    // one sample at the center of the pixel and what it is made of
    vec3f trace_surface(int i, int j, SurfaceSample& sample) const;
    // the colour of the pixel from the light it receives, reading the texture
    // where its ray meets the object; false if the ray misses the object
    bool shade_surface(int i, int j, const SurfaceSample& sample, vec3f& color) const;

    // Getters
    int getWidth() const;
    int getHeight() const;
    const AmbientLight& getAmbientLight() const;
    vec3f getCameraPosition() const;
    const std::list<AHittable*>& getHittables() const;
    const std::list<Light>& getLights() const;
    // get buffer
    vec3f* getPixels() const;

    // Setters
    void setAmbientLight(const AmbientLight& ambient_light);
    // every camera produces an image; the first one added is the one used by
    // raytrace_pixel. An empty name becomes camera<position>. Names are used in
    // file names, so they are limited to letters, digits, '-' and '_'
    void addCamera(const std::string& name, const Camera& camera);
    void addLight(const Light& light);
    void addHittable(AHittable* hittable);
    // how light travels; the scene takes ownership. Straight by default
    void setRayPath(RayPath* path);
    // the image of the file, loaded once and owned by the scene
    const Texture* loadTexture(const std::string& file);
    // relief from the heights of an image, owned by the scene. The technique of
    // ScenarioArgs replaces the given one; NULL if it is "off"
    const Relief* addRelief(const std::string& technique, const std::string& file,
        float scale, float depth);
    void setPixel(int i, int j, const vec3f& color);
    const vec3f& getPixel(int i, int j) const;

    // replaces the way hits are searched; the scene takes ownership
    void setAccelerator(Accelerator* accelerator);
    // must be called after adding shapes and before tracing; only the first
    // call after a change does any work
    void prepare();
    // renders into fname or, with several cameras, into one file per camera:
    // image.bmp becomes image_<name>.bmp
    void draw(const std::string& fname);
    // fills the pixels of row i between the samples taken every N pixels, by
    // interpolating or tracing. surfaces holds what each sample is made of, or
    // NULL without textures. Rows can be filled in parallel
    void fill_row(int i, int N, const SurfaceSample* surfaces);
};

#endif
