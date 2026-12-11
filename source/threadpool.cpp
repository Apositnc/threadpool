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

//提交任务 指向用户传来的一个继承自task的任务。这里sp指向基类
void ThreadPool::submitTask(std::shared_ptr<Task> sp)
{
    //获取 🔒 得到锁 才能访问临界区
    std::unique_lock<std::mutex> lock(task_que_mutex);

    //线程的通信 等待 看看任务队列满了没
    // while (task_que.size() == task_que_maxSize_threshhold)
    // {
    //     not_full.wait(lock);
    // }
    //当前线程休眠的同时，释放当前线程持有的互斥锁；等到线程被唤醒后，再重新获取互斥锁
    not_full.wait(lock,[&]()->bool 
        {return task_que.size() < task_que_maxSize_threshhold;}
    );

    //有空余就放入任务队列中
    task_que.emplace(sp);
    task_size++;
    //因为放入了任务 任务队列肯定不空了 notEmpty上通知
    not_empty.notify_all();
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
        auto ptr = std::make_unique<Thread>(std::bind(&ThreadPool::threadFunc,this));
        //unique需要移动转移所有权 他删掉了拷贝构造和 =
        threads_.emplace_back(std::move(ptr));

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




