#include "sampling/FullSampler.hpp"
#include "task/DrawRowTask.hpp"

void FullSampler::render(Scenario& scenario, int threads)
{
    std::vector<int> columns;
    for (int j = 0; j < scenario.getWidth(); ++j)
        columns.push_back(j);
    std::vector<Task*> tasks;
    for (int i = 0; i < scenario.getHeight(); ++i)
        tasks.push_back(new DrawRowTask(scenario, i, columns, 1));
    run_tasks(tasks, threads);
}
