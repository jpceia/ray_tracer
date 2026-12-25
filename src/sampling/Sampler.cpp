#include "sampling/Sampler.hpp"
#include "task/WorkManager.hpp"

void Sampler::run_tasks(std::vector<Task*>& tasks, int threads)
{
    WorkManager manager(threads);

    for (std::size_t i = 0; i < tasks.size(); ++i)
        manager.push_task(tasks[i]);
    tasks.clear();
    manager.push_task(NULL);
    manager.init();
    manager.wait();
}
