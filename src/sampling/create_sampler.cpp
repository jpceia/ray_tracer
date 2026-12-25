#include "sampling/create_sampler.hpp"
#include "sampling/AdaptiveSampler.hpp"
#include "sampling/BlockSampler.hpp"
#include "sampling/FullSampler.hpp"

const char* const SAMPLER_NAMES = "block|adaptive|full";
const char* const DEFAULT_SAMPLER = "block";

Sampler* create_sampler(const std::string& name)
{
    if (name == "block")
        return new BlockSampler();
    if (name == "adaptive")
        return new AdaptiveSampler();
    if (name == "full")
        return new FullSampler();
    return NULL;
}
