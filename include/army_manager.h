// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss 
{
// 在这里声明你的管理类
class ArmyManager
{
private:
    std::vector<std::shared_ptr<Unit>> heroes_;
    std::vector<std::shared_ptr<Unit>> enemies_;
public:
    //接收一个指向英雄的shared指针，将其加入“heroes_”队列
    //这里最好用unique，但是为了方便aliveof统一用unique
    void AddHero(std::shared_ptr<Unit> hero);

    //接收一个指向敌方的shared指针，将其加入“enemies_”队列
    void AddEnemy(std::shared_ptr<Unit> enemy);

    //查询指定阵营的存活单位，输入值1是己方0为敌方
    std::vector<Unit*> AliveOf(bool hero_side);
};
}  // namespace abyss

#endif  // ARMY_MANAGER_H_
