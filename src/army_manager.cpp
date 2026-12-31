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

} // namespace abyss
