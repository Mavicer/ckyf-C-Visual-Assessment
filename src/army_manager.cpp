#include "army_manager.h"
#include <utility>

namespace abyss {

void ArmyManager::AddHero(std::unique_ptr<Unit> hero)
{
    hero->Announce();
    heroes_.push_back(std::move(hero));
}

void ArmyManager::AddEnemy(std::unique_ptr<Unit> enemy)
{
    enemy->Announce();
    enemies_.push_back(std::move(enemy));
}

std::vector<Unit*> ArmyManager::AliveOf(bool hero_side)
{
    std::vector<Unit*> result;

    auto& units = hero_side ? heroes_ : enemies_;

    for (const auto& unit : units)
    {
        if(unit->Alive())
        result.push_back(unit.get());
    }
    return result;
}

} // namespace abyss
