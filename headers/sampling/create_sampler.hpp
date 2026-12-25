#ifndef CREATE_SAMPLER_HPP
# define CREATE_SAMPLER_HPP

# include <string>
# include "Sampler.hpp"

// Names accepted by create_sampler, for the usage message
extern const char* const SAMPLER_NAMES;
extern const char* const DEFAULT_SAMPLER;

// A new sampler owned by the caller, or NULL if the name is unknown
Sampler* create_sampler(const std::string& name);

#endif
