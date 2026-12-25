/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   WorkManager.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/03/10 23:23:03 by jpceia            #+#    #+#             */
/*   Updated: 2022/03/14 12:48:42 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "task/Task.hpp"
#include "task/TaskQueue.hpp"
#include "task/WorkManager.hpp"
#include <iostream>

void* WorkerThread(void *ptr)
{
    TaskQueue* taskQueue = (TaskQueue*)ptr;

    while (true)
    {
        Task *task = taskQueue->pop();
        if (!task)
            break ;
        try 
        {
            task->run();
        }
        catch (std::exception& e)
        {
            std::cerr << "Exception: " << e.what() << std::endl;
        }
        delete task;
    }
    return NULL;
}

WorkManager::WorkManager(int numWorkers) :
    _workers(new pthread_t[numWorkers]),
    _numWorkers(numWorkers),
    _created(0),
    _running(false)
{
}

WorkManager::WorkManager(WorkManager const &rhs) :
    _numWorkers(rhs._numWorkers),
    _created(0),
    _running(rhs._running)
{
    *this = rhs;
}

WorkManager::~WorkManager()
{
    this->wait();
    delete[] _workers;
}

WorkManager& WorkManager::operator=(WorkManager const &rhs)
{
    (void)rhs;
    return *this;
}

void WorkManager::wait()
{
    if (!_running)
        return ;
    for (int i = 0; i < _created; i++)
        pthread_join(_workers[i], NULL);
    // without any thread the queued tasks run here
    if (_created == 0)
        WorkerThread(&_taskQueue);
    _running = false;
}

void WorkManager::init()
{
    if (_running)
        return ;
    _created = 0;
    for (int i = 0; i < _numWorkers; i++)
        if (pthread_create(&_workers[_created], NULL, WorkerThread, (void*)&_taskQueue) == 0)
            ++_created;
    _running = true;
}

void WorkManager::push_task(Task* task)
{
    _taskQueue.push(task);
}

void WorkManager::reset()
{
    _taskQueue.reset();
}
