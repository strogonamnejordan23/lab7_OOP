#pragma once

#include "NPC.h"
#include <memory>

class Fighter {
public:
    Fighter() = default;
    
    bool canAttack(NPCType attacker, NPCType defender);
    void attack(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender);
};