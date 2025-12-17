#pragma once
#include <vector>
#include <memory>
#include <mutex>
#include <atomic>
#include "NPC.h"
#include "Fighter.h"
#include "BattleQueue.h"
#include "ThreadPool.h"

class GameEngine {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    mutable std::mutex npcs_mutex;
    
    BattleQueue battle_queue;
    ThreadPool movement_pool;
    ThreadPool battle_pool;
    
    std::mutex cout_mutex;
    std::atomic<bool> running{false};
    
    const int MAP_SIZE = 100;
    const int NUM_MOVEMENT_THREADS = 2;
    const int NUM_BATTLE_THREADS = 2;
    const int MAX_TURNS = 30;
    
    void initializeNPCs(int count);
    void movementWorker();
    void battleWorker();
    
    void safePrint(const std::string& message);
    
public:
    GameEngine();
    ~GameEngine();
    
    void start(int npc_count = 50);
    void stop();
    void printSurvivors();
};