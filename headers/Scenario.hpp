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
# include <string>
# include <vector>
# include "hittable/AHittable.hpp"
# include "Light.hpp"
# include "Camera.hpp"
# include "accel/Accelerator.hpp"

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
    bool _prepared; // the accelerator matches the list of shapes
    vec3f *_buf;
    Range _rng;

    Scenario(const Scenario& rhs);
    Scenario& operator=(const Scenario& rhs);

    vec3f _hit_light_contribution(const HitRecord &rec, const Light& light) const;
    vec3f _reflection_contribution(const HitRecord& rec, int n_reflections) const;
    vec3f _hit_color(const HitRecord& rec, int n_reflections) const;
    vec3f _raytrace_single(const Ray3f& primary_ray, int n_reflections) const;
    vec3f _raytrace_pixel_contribution(float a, float b) const;
    bool  _is_occluded(const Ray3f &ray, float max_dist) const;
    bool  _raytrace_hit(const Ray3f &ray, const Range& rng, HitRecord& rec) const;
    void  _render(const std::string& fname); // with the current camera
public:
    Scenario(const ScenarioArgs& args);
    // Destructor
    ~Scenario();

    vec3f raytrace_pixel(int i, int j, int antialias = 1) const;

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
};

#endif
