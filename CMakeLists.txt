cmake_minimum_required(VERSION 3.10)

project(thread_pool LANGUAGES CXX)

# 代码用到 std::thread / std::function / std::bind 等，需要 C++11 及以上
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 可执行文件 = 主函数 + 线程池实现
add_executable(thread_pool
    main.cpp
    source/threadpool.cpp
)

# 对应 compile_flags.txt 里的 -Iinclude
target_include_directories(thread_pool PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# std::thread 在 Linux 下需要链接 pthread
find_package(Threads REQUIRED)
target_link_libraries(thread_pool PRIVATE Threads::Threads)
