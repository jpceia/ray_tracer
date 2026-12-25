#include "test.hpp"
#include "task/WorkManager.hpp"

namespace
{
class CountTask : public Task
{
public:
    CountTask(int& slot) : _slot(slot) {}
    void run() { ++_slot; }

private:
    int& _slot;
};
}

TEST(tasks_run_even_without_worker_threads)
{
    int slot = 0;
    WorkManager manager(0);
    manager.push_task(new CountTask(slot));
    manager.push_task(NULL);
    manager.init();
    manager.wait();
    CHECK(slot == 1);
}
