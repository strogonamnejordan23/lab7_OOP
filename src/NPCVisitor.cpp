#include "../include/NPCVisitor.h"
#include "../include/NPC.h"
BattleVisitor::BattleVisitor(std::shared_ptr<NPC> attacker) : attacker(attacker), canAttack(false) {}
void BattleVisitor::visit(Orc *orc)
{
    if (!attacker)
        return;

    auto attackerType = attacker->getType();
    if (attackerType == NPCType::ORC)
    {
        canAttack = (orc->getType() == NPCType::BEAR || orc->getType() == NPCType::ORC);
    }
}

void BattleVisitor::visit(Squirrel *squirrel)
{
    if (!attacker)
        return;

    auto attackerType = attacker->getType();
    if (attackerType == NPCType::BEAR)
    {
        canAttack = true;
    }
    else
    {
        canAttack = false;
    }
}

void BattleVisitor::visit(Bear *bear)
{
    if (!attacker)
        return;

    auto attackerType = attacker->getType();
    if (attackerType == NPCType::ORC)
    {
        canAttack = true;
    }
    else if (attackerType == NPCType::BEAR)
    {
        canAttack = false;
    }
    else
    {
        canAttack = false;
    }
}

bool BattleVisitor::canAttackTarget() const
{
    return canAttack;
}

void BattleVisitor::reset()
{
    canAttack = false;
}