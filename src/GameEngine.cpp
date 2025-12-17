#include "../include/GameEngine.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <random>
#include <sstream>

GameEngine::GameEngine() {
    std::cout << "GameEngine created" << std::endl;
}

GameEngine::~GameEngine() {
    stop();
}

void GameEngine::initializeNPCs(int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> pos_dis(0, MAP_SIZE - 1);
    
    {
        std::lock_guard<std::mutex> lock(npcs_mutex);
        npcs.clear();
        
        for (int i = 0; i < count; ++i) {
            int x = pos_dis(gen);
            int y = pos_dis(gen);
            
            std::string type;
            if (i % 3 == 0) type = "orc";
            else if (i % 3 == 1) type = "bear";
            else type = "squirrel";
            
            auto npc = ::createNPC(type, type + "_" + std::to_string(i), x, y);
            if (npc) npcs.push_back(npc);
        }
    }
    
    std::cout << "Created " << count << " NPCs" << std::endl;
}

void GameEngine::movementWorker() {
    Fighter fighter;
    
    for (int turn = 1; turn <= MAX_TURNS && running; turn++) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        // Получаем список живых NPC
        std::vector<std::shared_ptr<NPC>> alive_npcs;
        {
            std::lock_guard<std::mutex> lock(npcs_mutex);
            for (const auto& npc : npcs) {
                if (npc->isAlive()) {
                    alive_npcs.push_back(npc);
                }
            }
        }
        
        // Двигаем NPC
        for (auto& npc : alive_npcs) {
            npc->move(MAP_SIZE, MAP_SIZE);
        }
        
        // Проверяем столкновения
        for (size_t i = 0; i < alive_npcs.size(); ++i) {
            for (size_t j = i + 1; j < alive_npcs.size(); ++j) {
                auto npc1 = alive_npcs[i];
                auto npc2 = alive_npcs[j];
                
                if (npc1->inAttackRange(npc2)) {
                    if (fighter.canAttack(npc1->getType(), npc2->getType())) {
                        {
                            std::lock_guard<std::mutex> lock(cout_mutex);
                            std::cout << npc1->getName() << " killed " << npc2->getName() << std::endl;
                        }
                        npc2->kill();
                    }
                }
            }
        }
        
        if (turn % 10 == 0) {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << "Turn " << turn << "/" << MAX_TURNS << std::endl;
        }
    }
}

void GameEngine::start(int npc_count) {
    running = true;
    
    initializeNPCs(npc_count);
    
    std::cout << "\n=== GAME STARTED ===" << std::endl;
    std::cout << "NPCs: " << npc_count << std::endl;
    std::cout << "Turns: " << MAX_TURNS << std::endl;
    std::cout << "==================" << std::endl;
    
    // Запускаем движение в основном потоке
    movementWorker();
    
    // Останавливаем
    running = false;
    
    printSurvivors();
}

void GameEngine::stop() {
    running = false;
}

void GameEngine::printSurvivors() {
    std::lock_guard<std::mutex> lock(npcs_mutex);
    
    std::cout << "\n=== FINAL RESULTS ===" << std::endl;
    std::cout << MAX_TURNS << " turns completed" << std::endl;
    
    int alive_count = 0;
    int dead_count = 0;
    int orc_count = 0;
    int bear_count = 0;
    int squirrel_count = 0;
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            alive_count++;
            
            switch (npc->getType()) {
                case NPCType::ORC: orc_count++; break;
                case NPCType::BEAR: bear_count++; break;
                case NPCType::SQUIRREL: squirrel_count++; break;
            }
        } else {
            dead_count++;
        }
    }
    
    std::cout << "\n=== SURVIVORS: " << alive_count << "/" << npcs.size() << " ===" << std::endl;
    std::cout << "Orcs: " << orc_count << std::endl;
    std::cout << "Bears: " << bear_count << std::endl;
    std::cout << "Squirrels: " << squirrel_count << std::endl;
    std::cout << "Dead: " << dead_count << std::endl;
    std::cout << "========================" << std::endl;
    
    if (alive_count > 0) {
        std::cout << "\n=== SURVIVOR LIST ===" << std::endl;
        for (const auto& npc : npcs) {
            if (npc->isAlive()) {
                std::cout << "- " << npc->getName() 
                         << " (" << npcTypeToString(npc->getType()) << ")"
                         << " at (" << npc->getX() << "," << npc->getY() << ")"<< std::endl;
            }
        }
        std::cout << "=====================" << std::endl;
    } else {
        std::cout << "\nNo survivors!" << std::endl;
    }
}