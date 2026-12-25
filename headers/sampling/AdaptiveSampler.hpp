#ifndef ADAPTIVESAMPLER_HPP
# define ADAPTIVESAMPLER_HPP

# include <vector>
# include "Sampler.hpp"
# include "PathSignature.hpp"
# include "Vector.hpp"

// Traces a coarse grid and halves its step down to one pixel. Each new point is
// interpolated if its neighbours agree (same path of the ray and similar colour,
// no rough surface) and traced otherwise. A point in the middle of a side only
// looks at the two ends of that side; the center of a square looks at its four
// corners. Small shapes are always traced where they appear on the screen.
class AdaptiveSampler : public Sampler
{
private:
    struct Sample
    {
        vec3f color;
        PathSignature path;
    };

    class RowTask;

    const int _step; // of the first grid, a power of two

    // the grid is padded so that its last row and column are beyond the image
    Scenario* _scenario;
    int _width;
    int _height;
    std::vector<Sample> _samples;
    std::vector<char> _forced; // pixels of the image that must be traced

    void _trace(int x, int y);
    void _refine(int x, int y, int dx, int dy);
    // runs one pass over the points (x0 + a * h, y0 + b * h)
    void _pass(int x0, int y0, int h, int dx, int dy, int threads);

public:
    static const int DEFAULT_STEP = 8;

    AdaptiveSampler(int step = DEFAULT_STEP);
    void render(Scenario& scenario, int threads);
};

#endif
