#include "threadpool.h"
#include <cstddef>
#include <ostream>
#include <thread>
#include <functional>
#include <iostream>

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
        //开始往线程列表里面添加线程 
        //列表里面是   Thread*类型 ,这里 创建线程需要 func 也就是绑定的threadFunc里面分配的函数
        //创建的时候要让Thread拿到线程函数 才能执行
        //std::bind：它将函数指针和对象实例绑定在一起，生成一个可调用对象（Functor）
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
    std::cout<<"test start"<<std::endl;
    std::cout<<std::this_thread::get_id()<<std::endl;
    std::cout<<"test end"<<std::endl;
}


//线程方法实现

//线程构造
Thread::Thread(ThreadFunc func)
    : func_(func)   
{

}
    //线程析构
Thread::~Thread()
{

}

void Thread::start()
{   //创建一个线程来执行一个线程函数
    std::thread t(func_);//线程对象t 线程函数func_
    t.detach();             //分离线程 不能出去括号就析构线程然后导致结束线程函数
    //pthread_detach



}




