#include <unistd.h>
#include "test.hpp"
#include "task/hardware_threads.hpp"

TEST(the_default_thread_count_is_the_number_of_processors)
{
    CHECK(hardware_threads() >= 1);
    CHECK(hardware_threads() == sysconf(_SC_NPROCESSORS_ONLN));
}
