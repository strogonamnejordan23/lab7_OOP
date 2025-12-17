#include "../include/ThreadPool.h"

ThreadPool::~ThreadPool() {
    stop();
    joinAll();
}

void ThreadPool::start(int num_threads, std::function<void()> worker_func) {
    running = true;
    
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([this, worker_func]() {
            while (running) {
                worker_func();
            }
        });
    }
}

void ThreadPool::stop() {
    running = false;
}

void ThreadPool::joinAll() {
    for (auto& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    threads.clear();
}