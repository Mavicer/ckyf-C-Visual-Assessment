#include "army_manager.h"
#include <utility>

namespace abyss {

void ArmyManager::AddHero(std::unique_ptr<Unit> hero)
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
    std::vector<Unit*> result;

    if (hero_side)
    {
        for (const auto& unit : heroes_)
        {
            if (unit->Alive())
            result.push_back(unit.get());
        }
    }
    else
    {
        for (const auto& unit : enemies_)
        {
            if (unit->Alive())
            result.push_back(unit.get());
        }
    }
    return result;
}

} // namespace abyss
