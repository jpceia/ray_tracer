#include "profile/Profiler.hpp"
#include "task/SurfaceTasks.hpp"

TraceSurfaceTask::TraceSurfaceTask(Scenario& scenario, int i, const std::vector<int>& columns,
    SurfaceSample* samples) :
    _scenario(scenario), _i(i), _columns(columns), _samples(samples)
{
}

void TraceSurfaceTask::run()
{
    profile::Work work(profile::SAMPLES);
    for (std::size_t k = 0; k < _columns.size(); ++k)
        _scenario.setPixel(_i, _columns[k],
            _scenario.trace_surface(_i, _columns[k], _samples[k]));
}

FillRowTask::FillRowTask(Scenario& scenario, int i, int N, const SurfaceSample* surfaces) :
    _scenario(scenario), _i(i), _N(N), _surfaces(surfaces)
{
}

void FillRowTask::run()
{
    profile::Work work(profile::FILL);
    _scenario.fill_row(_i, _N, _surfaces);
}
