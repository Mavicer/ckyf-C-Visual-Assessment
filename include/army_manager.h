// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {

// 在这里声明你的管理类
class ArmyManager
{
private:
    std::vector<std::unique_ptr<Unit>> heroes_;
    std::vector<std::unique_ptr<Unit>> enemies_;

public:
    void AddHero(std::unique_ptr<Unit> hero);
    void AddEnemy(std::unique_ptr<Unit> enemy);

    //查询指定阵营的存活单位
    std::vector<Unit*> AliveOf(bool hero_side);
};

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
