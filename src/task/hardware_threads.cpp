#include <unistd.h>
#include "task/hardware_threads.hpp"

int hardware_threads()
{
    long count = sysconf(_SC_NPROCESSORS_ONLN);

    return count < 1 ? 1 : static_cast<int>(count);
}
