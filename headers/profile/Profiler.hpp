#ifndef PROFILER_HPP
# define PROFILER_HPP

# include <ctime>
# include <ostream>

// Where the time goes. Only in builds with PROFILE defined (make PROFILE=1 or
// make DEBUG=1): otherwise the templates below are instantiated empty and the
// compiler removes every use.
namespace profile
{

# ifdef PROFILE
const bool ENABLED = true;
# else
const bool ENABLED = false;
# endif

enum Stage { LOAD, PREPARE, SAMPLES, FILL, EDGES, ANTIALIAS, WRITE, STAGES };

enum Counter
{
    PRIMARY_RAYS, SHADOW_RAYS, REFLECTION_RAYS,
    INTERPOLATED_PIXELS, TRACED_PIXELS, SHADED_PIXELS, ANTIALIASED_PIXELS,
    COUNTERS
};

// totals of the whole program, in microseconds and in units
extern unsigned long wall_time[STAGES];
extern unsigned long cpu_time[STAGES];
extern unsigned long totals[COUNTERS];
// counts of one thread, so that counting needs no lock
extern __thread unsigned long local_counts[COUNTERS];

// adds the counts of this thread to the totals
void flush();
// the table of stages and counters; prints nothing when disabled
void report(std::ostream& out);

// adds to total the time between its construction and its destruction
template <bool On>
class ScopedTimer
{
public:
    ScopedTimer(unsigned long&, clockid_t) {}
};

template <>
class ScopedTimer<true>
{
public:
    ScopedTimer(unsigned long& total, clockid_t clock) : _total(total), _clock(clock)
    {
        clock_gettime(_clock, &_start);
    }

    ~ScopedTimer()
    {
        struct timespec end;
        clock_gettime(_clock, &end);
        __sync_fetch_and_add(&_total, static_cast<unsigned long>(
            (end.tv_sec - _start.tv_sec) * 1000000L + (end.tv_nsec - _start.tv_nsec) / 1000));
    }

private:
    ScopedTimer(const ScopedTimer& rhs);
    ScopedTimer& operator=(const ScopedTimer& rhs);

    unsigned long& _total;
    const clockid_t _clock;
    struct timespec _start;
};

// a stage seen from the main thread: elapsed time
class Phase
{
public:
    Phase(Stage stage) : _timer(wall_time[stage], CLOCK_MONOTONIC) {}

private:
    ScopedTimer<ENABLED> _timer;
};

// one task of a stage: processor time of its thread, and its counts
class Work
{
public:
    Work(Stage stage) : _timer(cpu_time[stage], CLOCK_THREAD_CPUTIME_ID) {}
    ~Work()
    {
        if (ENABLED)
            flush();
    }

private:
    ScopedTimer<ENABLED> _timer;
};

template <Counter C>
inline void count(unsigned long amount = 1)
{
    if (ENABLED)
        local_counts[C] += amount;
}

}

#endif
