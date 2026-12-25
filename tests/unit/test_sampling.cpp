// Samplers against tracing every pixel
#include <cmath>
#include "test.hpp"
#include "sampling/AdaptiveSampler.hpp"
#include "sampling/FullSampler.hpp"

static std::vector<vec3f> render(Scenario& scenario, Sampler& sampler, int threads)
{
    scenario.prepare();
    sampler.render(scenario, threads);
    return std::vector<vec3f>(scenario.getPixels(),
        scenario.getPixels() + scenario.getWidth() * scenario.getHeight());
}

// pixels with a channel more than 8 levels away
static int wrong_pixels(const std::vector<vec3f>& a, const std::vector<vec3f>& b)
{
    int count = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t c = 0; c < 3; ++c)
            if (std::fabs(a[i][c] - b[i][c]) > 8 / 255.0f)
            {
                ++count;
                break;
            }
    return count;
}

static int errors(const char* const* lines, int n, int width, int height)
{
    Scenario* scenario = make_scene(lines, n, scenario_args(width, height));
    FullSampler full;
    AdaptiveSampler adaptive;
    std::vector<vec3f> reference = render(*scenario, full, 4);
    int count = wrong_pixels(reference, render(*scenario, adaptive, 4));
    delete scenario;
    return count;
}

static const char* const MIRRORS[] = {
    "A 0.3 255,255,255",
    "C 0,1,-10 0,-0.1,1 60",
    "l 4,6,-6 0.7",
    "pl 0,-2,0 0,1,0 200,200,200 1 1 0.5 30 0.7",
    "sp 0,0,0 1.5 255,0,0 1 1 0.5 30",
    "sp 3,0,2 1 0,0,255 1 1 1 30 0.8",
};

TEST(adaptive_sampling_matches_mirrors_and_shadows)
{
    // at most 0.1% of the pixels, on an image whose size is not on the grid
    CHECK(errors(MIRRORS, 6, 203, 149) <= 30);
}

TEST(adaptive_sampling_traces_every_pixel_of_rough_surfaces)
{
    const char* const lines[] = {
        "A 0.5 255,255,255",
        "C 0,3,-10 0,-0.4,1 60",
        "l 4,6,-6 0.7",
        "pl 0,0,0 0,1,0 200,200,200 1 1 0 0 0 0.5",
    };
    CHECK(errors(lines, 4, 97, 71) == 0);
}

TEST(adaptive_sampling_keeps_objects_smaller_than_its_grid)
{
    const char* const lines[] = {
        "A 1 255,255,255",
        "C 0,0,-10 0,0,1 60",
        "sp 0.31,0.17,0 0.06 255,0,0",
        "sp -2.13,1.07,0 0.05 0,255,0",
    };
    CHECK(errors(lines, 4, 160, 120) == 0);
}

TEST(adaptive_sampling_does_not_depend_on_the_threads)
{
    Scenario* scenario = make_scene(MIRRORS, 6, scenario_args(160, 120));
    AdaptiveSampler sampler;
    std::vector<vec3f> one = render(*scenario, sampler, 1);
    std::vector<vec3f> many = render(*scenario, sampler, 8);
    int differences = 0;
    for (std::size_t i = 0; i < one.size(); ++i)
        if ((one[i] - many[i]).lengthSquared() != 0)
            ++differences;
    CHECK(differences == 0);
    delete scenario;
}
