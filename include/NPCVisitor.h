#ifndef NPCVISITOR_H
#define NPCVISITOR_H

#include "NPC.h"

class Orc;
class Squirrel;
class Bear;

class NPCVisitor
{
public:
    virtual ~NPCVisitor() = default;

    virtual void visit(Orc *orc) = 0;
    virtual void visit(Squirrel *squirrel) = 0;
    virtual void visit(Bear *bear) = 0;
};

class BattleVisitor : public NPCVisitor
{
private:
    std::shared_ptr<NPC> attacker;
    bool canAttack;

public:
    BattleVisitor(std::shared_ptr<NPC> attacker);

    void visit(Orc *orc) override;
    void visit(Squirrel *squirrel) override;
    void visit(Bear *bear) override;

    bool canAttackTarget() const;
    void reset();
};

#endif