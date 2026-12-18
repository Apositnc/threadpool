
#include "threadpool.h"
#include <chrono>
#include <cstdio>
#include <iostream>
#include <memory>
#include <thread>

class tasktest:public Task
{
public:
    void run()
    {
        std::cout<<"aaa "<<std::endl;
        std::cout<<std::this_thread::get_id()<<std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
        std::cout<<"bbb "<<std::endl;
    }
};


int main()
{
    ThreadPool pool;
    pool.start();
    pool.submitTask(std::make_shared<tasktest>());
    pool.submitTask(std::make_shared<tasktest>());
    pool.submitTask(std::make_shared<tasktest>());
    pool.submitTask(std::make_shared<tasktest>());
    pool.submitTask(std::make_shared<tasktest>());

    getchar();
    return 0;
}