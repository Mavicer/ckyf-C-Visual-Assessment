// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。

#include "stages.h"
#include "enemy.h"
#include <memory>
#include "robot.h"

namespace abyss 
{
void SpawnHeroes(ArmyManager& army)
{
    army.AddHero(std::make_unique<Warrior>("warrior"));
    army.AddHero(std::make_unique<Shield>("shield"));
    army.AddHero(std::make_unique<Cleric>("cleric"));
}

void Stage1(ArmyManager& army)
{
    army.AddEnemy(std::make_shared<Goblin>("gob1"));
    army.AddEnemy(std::make_shared<Goblin>("gob2"));
    army.AddEnemy(std::make_shared<SkeletonArcher>("a1"));
    army.AddEnemy(std::make_shared<SkeletonArcher>("a2"));
    army.AddEnemy(std::make_shared<SkeletonArcher>("a3"));

    SpawnHeroes(army);
}

void Stage2(ArmyManager& army)
{
    army.AddEnemy(std::make_shared<Mage>("mage"));
    army.AddEnemy(std::make_shared<Sg>("sg1"));
    army.AddEnemy(std::make_shared<Sg>("sg2"));

    SpawnHeroes(army);
}

void Stage3(ArmyManager& army)
{
    army.AddEnemy(std::make_shared<Dragon>("dragon"));

    SpawnHeroes(army);
}
}  // namespace abyss
