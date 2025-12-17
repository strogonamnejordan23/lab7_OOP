#pragma once

#include <vector>
#include <thread>
#include <functional>
#include <atomic>

class ThreadPool {
private:
    std::vector<std::thread> threads;
    std::atomic<bool> running{false};
    
public:
    ThreadPool() = default;
    ~ThreadPool();
    
    void start(int num_threads, std::function<void()> worker_func);
    void stop();
    void joinAll();
};