#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include "NPC.h"

struct BattleTask {
    std::shared_ptr<NPC> attacker;
    std::shared_ptr<NPC> defender;
};

class BattleQueue {
private:
    std::queue<BattleTask> queue;
    std::mutex mtx;
    std::condition_variable cv;
    bool stopped = false;
    
public:
    void push(BattleTask task);
    bool pop(BattleTask& task);
    void stop();
    size_t size();
};