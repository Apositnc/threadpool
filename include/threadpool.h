#ifndef _THREAD_POOL_H
#define _THREAD_POOL_H



#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <functional>
#include <queue>
#include <vector>
#include <memory>
#include <mutex>


//task抽象基类
//用户可以重新task的run实现自定义
class Task
{
public:
    virtual void run()=0;

    virtual ~Task()=default;
};
//线程池的模式
enum class PoolMode
{
    MOD_FIXED,  //固定数量
    MOD_CACHED  //可变数量
};


//线程类型
class Thread
{
public:
    //std::function<void()> 抹平不同可调用对象的类型差异，统一转换为标准的 C 风格调用接口。
    using ThreadFunc = std::function<void()>;

    //线程构造 创建一个线程对象时，必须塞一个干活的任务 func
    Thread(ThreadFunc func);
    //线程析构
    ~Thread();
    //启动线程
    void start();

private:
    ThreadFunc func_;
};

//线程池
class ThreadPool
{

public:
    ThreadPool();
    ~ThreadPool();

    //开启线程池
    void start(size_t num = 4);

    //设置模式
    void setmode(PoolMode mode);

    //设置任务队列上限
    void setTaskQueMaxThreshHold(size_t threshhold);

    //提交任务
    void submitTask(std::shared_ptr<Task> sp);

    //设置初始线程数量
    //void setInitThreadSize(size_t num);

    
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&)=delete;
    
private:
    void threadFunc();

private:
    std::vector<std::unique_ptr<Thread>> threads_;      //池子里的线程列表

    size_t init_thread_size;            //初始线程数量
    size_t max_thread_size;             

    //传入指针要注意不能是临时对象 
    //不能直接用基类的裸指针
    //std::queue<Task*>
    std::queue<std::shared_ptr<Task>> task_que; //任务队列
    std::atomic_uint task_size;         //任务数量

    size_t task_que_maxSize_threshhold;  //任务队列数量上限

    std::mutex task_que_mutex;          //任务队列线程安全

    std::condition_variable not_full;   //队列非满
    std::condition_variable not_empty;  //队列非空

    PoolMode pool_mode;
};


#endif