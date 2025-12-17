#include <gtest/gtest.h>
#include "../include/NPC.h"
#include "../include/NPCmaker.h"
#include "../include/Fighter.h"
#include <memory>

TEST(BasicTest, NPCCreation)
{
    auto npc = NPCmaker::createNPC("orc", "Test", 100, 100);
    EXPECT_TRUE(npc != nullptr);
    EXPECT_EQ(npc->getName(), "Test");
    EXPECT_TRUE(npc->isAlive());
}

TEST(BasicTest, BattleRules)
{
    Fighter fighter;
    EXPECT_TRUE(fighter.canAttack(NPC_ORC, NPC_BEAR));
    EXPECT_TRUE(fighter.canAttack(NPC_ORC, NPC_ORC));
    EXPECT_TRUE(fighter.canAttack(NPC_BEAR, NPC_SQUIRREL));
    EXPECT_FALSE(fighter.canAttack(NPC_SQUIRREL, NPC_ORC));
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}