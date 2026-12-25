#ifndef CREATE_ACCELERATOR_HPP
# define CREATE_ACCELERATOR_HPP

# include <string>
# include "Accelerator.hpp"

// Names accepted by create_accelerator, for the usage message
extern const char* const ACCELERATOR_NAMES;
extern const char* const DEFAULT_ACCELERATOR;

// A new accelerator owned by the caller, or NULL if the name is unknown
Accelerator* create_accelerator(const std::string& name);

#endif
