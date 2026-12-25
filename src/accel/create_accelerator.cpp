#include "accel/create_accelerator.hpp"
#include "accel/LinearAccelerator.hpp"
#include "accel/MedianAccelerator.hpp"
#include "accel/SAHAccelerator.hpp"

const char* const ACCELERATOR_NAMES = "median|sah|linear";
const char* const DEFAULT_ACCELERATOR = "median";

Accelerator* create_accelerator(const std::string& name)
{
    if (name == "median")
        return new MedianAccelerator();
    if (name == "sah")
        return new SAHAccelerator();
    if (name == "linear")
        return new LinearAccelerator();
    return NULL;
}
