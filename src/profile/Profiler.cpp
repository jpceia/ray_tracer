#include <cstdio>
#include "profile/Profiler.hpp"

namespace profile
{

unsigned long wall_time[STAGES];
unsigned long cpu_time[STAGES];
unsigned long totals[COUNTERS];
__thread unsigned long local_counts[COUNTERS];

void flush()
{
    for (int c = 0; c < COUNTERS; ++c)
    {
        __sync_fetch_and_add(&totals[c], local_counts[c]);
        local_counts[c] = 0;
    }
}

void report(std::ostream& out)
{
    if (!ENABLED)
        return;
    static const char* const STAGE_NAMES[STAGES] = {
        "load scene", "build accelerator", "samples (1 in 16)", "fill the rest",
        "find edges", "anti-aliasing", "write file"
    };
    static const char* const COUNTER_NAMES[COUNTERS] = {
        "primary rays", "shadow rays", "reflection rays", "pixels interpolated",
        "pixels traced to fill", "pixels shaded from their light", "pixels anti-aliased"
    };
    char line[96];

    flush();
    std::snprintf(line, sizeof(line), "%-32s %12s %12s\n", "stage", "elapsed ms", "cpu ms");
    out << line;
    for (int s = 0; s < STAGES; ++s)
    {
        std::snprintf(line, sizeof(line), "%-32s %12.1f %12.1f\n", STAGE_NAMES[s],
            wall_time[s] / 1000.0, cpu_time[s] / 1000.0);
        out << line;
    }
    for (int c = 0; c < COUNTERS; ++c)
    {
        std::snprintf(line, sizeof(line), "%-32s %12lu\n", COUNTER_NAMES[c], totals[c]);
        out << line;
    }
}

}
