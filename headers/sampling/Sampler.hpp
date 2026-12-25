#ifndef SAMPLER_HPP
# define SAMPLER_HPP

# include <vector>
# include "task/Task.hpp"

class Scenario;

// Produces the image at one sample per pixel; anti-aliasing comes afterwards.
// A derived class chooses which pixels are traced and which are deduced.
class Sampler
{
private:
    // non copyable
    Sampler(const Sampler& rhs);
    Sampler& operator=(const Sampler& rhs);

protected:
    Sampler() {}

public:
    virtual ~Sampler() {}

    // fills every pixel of the scenario, which must be prepared
    virtual void render(Scenario& scenario, int threads) = 0;

    // runs the tasks in worker threads and waits; takes ownership of them
    static void run_tasks(std::vector<Task*>& tasks, int threads);
};

#endif
