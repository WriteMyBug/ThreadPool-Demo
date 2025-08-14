#include <iostream>
#include "task_queue.hpp"

TaskQueue::TaskQueue() {
    pthread_mutex_init(&m_mutex, nullptr);
}

TaskQueue::~TaskQueue() {
    pthread_mutex_destroy(&m_mutex);
}

void TaskQueue::addTask(Task & task) {
    //任务队列容器是共享资源，操作时要加锁
    pthread_mutex_lock(&m_mutex);
    m_queue.push(task);
    pthread_mutex_unlock(&m_mutex);
}

void TaskQueue::addTask(callback func, void* arg) {
    Task task(func, arg);
    pthread_mutex_lock(&m_mutex);
    m_queue.push(task);
    pthread_mutex_unlock(&m_mutex);
}

Task TaskQueue::takeTask() {
    Task tmp;
    pthread_mutex_lock(&m_mutex);
    if (!m_queue.empty()) {
        tmp = m_queue.front();
        m_queue.pop();
    }
    pthread_mutex_unlock(&m_mutex);
    return tmp;
}