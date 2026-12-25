#include <stdexcept>
#include "sampling/AdaptiveSampler.hpp"
#include "sampling/small_objects.hpp"
#include "Scenario.hpp"

// largest squared colour difference between points that can be interpolated
static const float TOLERANCE = 1e-4f;

// One row of a pass. A pass only reads points of the previous ones and each task
// writes its own row, so no lock is needed. With dx = dy = 0 the points are
// traced; otherwise they are refined from their neighbours.
class AdaptiveSampler::RowTask : public Task
{
private:
    AdaptiveSampler& _sampler;
    const int _x0, _y, _h, _dx, _dy;

public:
    RowTask(AdaptiveSampler& sampler, int x0, int y, int h, int dx, int dy) :
        _sampler(sampler), _x0(x0), _y(y), _h(h), _dx(dx), _dy(dy) {}

    void run()
    {
        for (int x = _x0; x < _sampler._width; x += _h)
            if (_dx == 0 && _dy == 0)
                _sampler._trace(x, _y);
            else
                _sampler._refine(x, _y, _dx, _dy);
    }
};

AdaptiveSampler::AdaptiveSampler(int step) :
    _step(step),
    _scenario(NULL),
    _width(0),
    _height(0)
{
    if (step < 1 || (step & (step - 1)) != 0)
        throw std::invalid_argument("The sampling step must be a power of two");
}

void AdaptiveSampler::_trace(int x, int y)
{
    Sample& sample = _samples[y * _width + x];
    sample.color = _scenario->trace_sample(y, x, sample.path);
}

// The neighbours are at (+-dx, +-dy): two of them on a side, four for a center
void AdaptiveSampler::_refine(int x, int y, int dx, int dy)
{
    const int width = _scenario->getWidth();
    if (x < width && y < _scenario->getHeight() && _forced[y * width + x])
        return _trace(x, y);

    const Sample* around[4];
    int count = 0;
    for (int sy = dy ? -1 : 0; sy <= (dy ? 1 : 0); sy += 2)
        for (int sx = dx ? -1 : 0; sx <= (dx ? 1 : 0); sx += 2)
            around[count++] = &_samples[(y + sy * dy) * _width + x + sx * dx];

    vec3f sum = around[0]->color;
    if (around[0]->path.rough)
        return _trace(x, y);
    for (int i = 1; i < count; ++i)
    {
        if (!(around[i]->path == around[0]->path))
            return _trace(x, y);
        for (int j = 0; j < i; ++j)
            if ((around[i]->color - around[j]->color).lengthSquared() > TOLERANCE)
                return _trace(x, y);
        sum += around[i]->color;
    }
    sum /= count;
    Sample& sample = _samples[y * _width + x];
    sample.color = sum;
    sample.path = around[0]->path;
}

void AdaptiveSampler::_pass(int x0, int y0, int h, int dx, int dy, int threads)
{
    std::vector<Task*> tasks;
    for (int y = y0; y < _height; y += h)
        tasks.push_back(new RowTask(*this, x0, y, h, dx, dy));
    run_tasks(tasks, threads);
}

void AdaptiveSampler::render(Scenario& scenario, int threads)
{
    const int width = scenario.getWidth();
    const int height = scenario.getHeight();

    _scenario = &scenario;
    _width = (width - 1 + _step - 1) / _step * _step + 1;
    _height = (height - 1 + _step - 1) / _step * _step + 1;
    _samples.assign(_width * _height, Sample());
    _forced.assign(width * height, 0);
    // a shape at least this wide cannot fit between the points of the first grid
    mark_small_objects(scenario, 1.5f * _step, _forced);

    _pass(0, 0, _step, 0, 0, threads);
    for (int h = _step; h > 1; h /= 2)
    {
        int k = h / 2;
        _pass(k, k, h, k, k, threads); // centers of the squares
        _pass(k, 0, h, k, 0, threads); // middle of the horizontal sides
        _pass(0, k, h, 0, k, threads); // middle of the vertical sides
    }

    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            scenario.setPixel(i, j, _samples[i * _width + j].color);
    std::vector<Sample>().swap(_samples);
    std::vector<char>().swap(_forced);
}
