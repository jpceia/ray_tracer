#ifndef FULLSAMPLER_HPP
# define FULLSAMPLER_HPP

# include "Sampler.hpp"

// Traces every pixel: the reference for the other samplers
class FullSampler : public Sampler
{
public:
    void render(Scenario& scenario, int threads);
};

#endif
