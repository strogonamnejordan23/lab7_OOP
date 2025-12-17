#include "../include/BattleQueue.h"

void BattleQueue::push(BattleTask task) {
    std::lock_guard<std::mutex> lock(mtx);
    queue.push(task);
    cv.notify_one();
}

bool BattleQueue::pop(BattleTask& task) {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this]() { return !queue.empty() || stopped; });
    
    if (stopped && queue.empty()) {
        return false;
    }
    
    if (!queue.empty()) {
        task = queue.front();
        queue.pop();
        return true;
    }
    
    return false;
}

void BattleQueue::stop() {
    std::lock_guard<std::mutex> lock(mtx);
    stopped = true;
    cv.notify_all();
}

size_t BattleQueue::size() {
    std::lock_guard<std::mutex> lock(mtx);
    return queue.size();
}