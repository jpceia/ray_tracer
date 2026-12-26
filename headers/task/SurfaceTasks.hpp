#ifndef SURFACETASKS_HPP
# define SURFACETASKS_HPP

# include <vector>
# include "Scenario.hpp"
# include "task/Task.hpp"

// Traces pixels of one row and keeps what each one is made of
class TraceSurfaceTask : public Task
{
public:
    TraceSurfaceTask(Scenario& scenario, int i, const std::vector<int>& columns,
        SurfaceSample* samples);
    void run();

private:
    Scenario& _scenario;
    int _i;
    std::vector<int> _columns;
    SurfaceSample* _samples; // one per column
};

// Fills the pixels of one row between the samples
class FillRowTask : public Task
{
public:
    FillRowTask(Scenario& scenario, int i, int N, const SurfaceSample* surfaces);
    void run();

private:
    Scenario& _scenario;
    int _i;
    int _N;
    const SurfaceSample* _surfaces;
};

#endif
