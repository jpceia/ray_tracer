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

// Shades pixels of one row from their interpolated light, tracing those whose
// ray misses the object
class ShadeSurfaceTask : public Task
{
public:
    struct Pixel
    {
        int column;
        SurfaceSample sample;
    };

    ShadeSurfaceTask(Scenario& scenario, int i, const std::vector<Pixel>& pixels);
    void run();

private:
    Scenario& _scenario;
    int _i;
    std::vector<Pixel> _pixels;
};

#endif
