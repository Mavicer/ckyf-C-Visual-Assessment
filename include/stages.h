// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"
#include "robot.h"

namespace abyss 
{

// 在这里声明构造三关的函数
void SpawnHeroes(ArmyManager& army);

void Stage1(ArmyManager& army);

void Stage2(ArmyManager& army);

void Stage3(ArmyManager& army);
}  // namespace abyss

#endif  // STAGES_H_
