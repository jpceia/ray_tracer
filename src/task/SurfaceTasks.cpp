#include "task/SurfaceTasks.hpp"

TraceSurfaceTask::TraceSurfaceTask(Scenario& scenario, int i, const std::vector<int>& columns,
    SurfaceSample* samples) :
    _scenario(scenario), _i(i), _columns(columns), _samples(samples)
{
}

void TraceSurfaceTask::run()
{
    for (std::size_t k = 0; k < _columns.size(); ++k)
        _scenario.setPixel(_i, _columns[k],
            _scenario.trace_surface(_i, _columns[k], _samples[k]));
}

ShadeSurfaceTask::ShadeSurfaceTask(Scenario& scenario, int i, const std::vector<Pixel>& pixels) :
    _scenario(scenario), _i(i), _pixels(pixels)
{
}

void ShadeSurfaceTask::run()
{
    for (std::size_t k = 0; k < _pixels.size(); ++k)
    {
        const int j = _pixels[k].column;
        vec3f color;
        if (!_scenario.shade_surface(_i, j, _pixels[k].sample, color))
            color = _scenario.raytrace_pixel(_i, j, 1);
        _scenario.setPixel(_i, j, color);
    }
}
