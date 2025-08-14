#pragma once
#include <pthread.h>
#include "task_queue.hpp"
//线程池类声明
class ThreadPool
{
private:
    pthread_mutex_t m_lock;//这是整个线程池类的互斥锁
    pthread_cond_t m_notEmpty;//这是用于生产者和消费者通信的条件变量
    pthread_t* m_threadIDs;
    pthread_t m_managerID;
    TaskQueue* m_taskQ;
    int m_minNum;
    int m_maxNum;
    int m_busyNum;
    int m_aliveNum;
    int m_exitNum;
    bool m_shutdown = false;
    static const int NUMBER;
    //工作的线程任务函数
    static void* worker(void* arg);

    //管理者线程的任务函数
    static void* manager(void* arg);
    void threadExit();

    /*此处两个函数声明成为静态成员函数的目的是：后续的创建工作线程和管理者线程函数中，需要传入这两个函数指针
    但是如果将这两个函数定义为普通的成员函数，则会导致一个问题：这两个函数的地址是类实例化时才有的，
    因此不能直接传入创建函数中，而静态成员函数则无需实例化就存在自己的地址*/

public:
    ThreadPool(int, int);
    ~ThreadPool();
    void addTask(Task);
    int getBusyNumber();
    int getAliveNumber();
};


