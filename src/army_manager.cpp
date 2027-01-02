#include "army_manager.h"
#include <utility>

namespace abyss 
{
void ArmyManager::AddHero(std::shared_ptr<Unit> hero)
{
    hero->Announce();
    heroes_.push_back(std::move(hero));
}

void ArmyManager::AddEnemy(std::shared_ptr<Unit> enemy)
{
    enemy->Announce();
    enemies_.push_back(std::move(enemy));
}

std::vector<Unit*> ArmyManager::AliveOf(bool hero_side)
{
    //创建建一个容器，用来储存Unit类指针对象
    std::vector<Unit*> result;

    //输入的查询对象是hero方？是就在heroes_里面遍历，否就在enemies_里面遍历
    for(const auto& unit : (hero_side ? heroes_ : enemies_))
    {
        if (unit->Alive())
        result.push_back(unit.get());
    }
    return result;
}

} // namespace abyss
