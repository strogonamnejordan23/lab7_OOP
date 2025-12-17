#include "../include/Fighter.h"
#include <iostream>

bool Fighter::canAttack(NPCType attacker, NPCType defender) {
    if (attacker == NPCType::ORC) {
        return (defender == NPCType::ORC || defender == NPCType::BEAR);
    } else if (attacker == NPCType::BEAR) {
        return (defender == NPCType::SQUIRREL);
    } else if (attacker == NPCType::SQUIRREL) {
        return false;
    }
    
    return false;
}

void Fighter::attack(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) {
    if (!attacker || !defender) return;
    
    if (!attacker->isAlive() || !defender->isAlive()) return;
    
    if (canAttack(attacker->getType(), defender->getType())) {
        defender->kill();
    }
}