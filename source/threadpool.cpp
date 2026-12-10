#include "threadpool.h"
#include <cstddef>
#include <functional>

const size_t task_max = 1024;

ThreadPool::ThreadPool() 
    : init_thread_size(4)
    ,task_size(0)
    ,task_que_maxSize_threshhold(task_max)
    ,pool_mode(PoolMode::MOD_FIXED)
{

}

//线程池析构
ThreadPool::~ThreadPool()
{}

//设置任务队列上限
void ThreadPool::setTaskQueMaxThreshHold(size_t threshhold)
{
    task_que_maxSize_threshhold = threshhold;
}

//提交任务
void ThreadPool::submitTask(std::shared_ptr<Task> sp)
{

}

//设置模式
void ThreadPool::setmode(PoolMode mode)
{
    pool_mode=mode;
}

//设置初始线程数量
// void ThreadPool::setInitThreadSize(size_t num)
// {
//     init_thread_size = num;
// }

//开启线程池
void ThreadPool::start(size_t num)
{
    init_thread_size = num;
    //创建
    for(size_t i=0;i<init_thread_size;i++)
    {
        //创建的时候要让Thread拿到线程函数 才能执行
        threads_.emplace_back(new Thread(std::bind(&ThreadPool::threadFunc,this)));
    }
    //启动
    for(size_t i=0;i<init_thread_size;i++)
    {
        threads_[i]->start();
    }
}

void ThreadPool::threadFunc()
{

}
//线程方法实现

void Thread::start()
{

}




