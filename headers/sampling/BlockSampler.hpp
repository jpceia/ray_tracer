#ifndef BLOCKSAMPLER_HPP
# define BLOCKSAMPLER_HPP

# include "Sampler.hpp"

// Traces one pixel of each 4x4 block, then traces a block entirely if the colours
// of its corners differ and interpolates it otherwise. Fast, but what falls
// between the corners is lost.
class BlockSampler : public Sampler
{
public:
    void render(Scenario& scenario, int threads);
};

#endif
