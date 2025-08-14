#pragma once
#include <pthread.h>
#include <queue>
//定义任务结构体
/*问题1：函数指针类型是不是太单一，只能指向特定返回值和特定参数的函数
问题2：成员变量的参数用来做什么？
*/
using callback = void(*)(void*);
struct Task {
    callback function;
    void* arg;
    Task() {
        function = nullptr;
        arg = nullptr;
    }
    Task(callback f, void* arg) {
        function = f;
        this->arg = arg;
    }
};

//任务队列
class TaskQueue {
private:
    pthread_mutex_t m_mutex;
    std::queue<Task> m_queue;

public:
    TaskQueue();
    ~TaskQueue();

    //添加任务
    void addTask(Task &);
    void addTask(callback, void*);

    //取出任务
    Task takeTask();

    //获取当前队列中的任务数量
    inline int taskNumber() {
        return m_queue.size();
    }
};
