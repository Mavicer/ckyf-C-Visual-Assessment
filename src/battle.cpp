#include "battle.h"
#include "army_manager.h"
#include "enemy.h"

#include <memory>

namespace abyss {

void RunAllStages()
{
    // 后续实现
    ArmyManager army;

    // 第一关：敌军登场
    army.AddEnemy(std::make_unique<Goblin>("gob1"));
    army.AddEnemy(std::make_unique<Goblin>("gob2"));

    army.AddEnemy(std::make_unique<SkeletonArcher>("a1"));
    army.AddEnemy(std::make_unique<SkeletonArcher>("a2"));
    army.AddEnemy(std::make_unique<SkeletonArcher>("a3"));
}

}// namespace abyss
