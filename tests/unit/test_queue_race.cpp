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

TEST(tasks_pushed_while_workers_are_running_all_execute)
{
    for (int round = 0; round < 200; ++round)
    {
        int slots[64] = {0};
        WorkManager manager(4);
        manager.init();
        for (int i = 0; i < 64; ++i)
            manager.push_task(new CountTask(slots[i]));
        manager.push_task(NULL);
        manager.wait();
        for (int i = 0; i < 64; ++i)
            if (slots[i] != 1)
            {
                CHECK(slots[i] == 1);
                return;
            }
    }
}
