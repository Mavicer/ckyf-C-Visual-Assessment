#include "battle.h"
#include "army_manager.h"
#include "enemy.h"
#include "robot.h"
#include "report.h"


#include <memory>

namespace abyss {

class BattleField : public BattleContext
{
private:
    ArmyManager& army_;

public:
    BattleField(ArmyManager& army) : army_(army) {}

    std::vector<Unit*> AliveOf(bool hero_side) override
    {
        return army_.AliveOf(hero_side);
    }

    void SpawnEnemy(const std::string& id,
    const std::string& name,int hp, int atk) override
    {}

    void SpawnEnemyUnit(std::shared_ptr<Unit> unit) override
    {}

    void Petrify(const std::string& unit_id, int turns) override
    {}
};

void RunAllStages()
{
    ArmyManager army;

    // 第一关：敌军登场
    army.AddEnemy(std::make_unique<Goblin>("gob1"));
    army.AddEnemy(std::make_unique<Goblin>("gob2"));

    army.AddEnemy(std::make_unique<SkeletonArcher>("a1"));
    army.AddEnemy(std::make_unique<SkeletonArcher>("a2"));
    army.AddEnemy(std::make_unique<SkeletonArcher>("a3"));

    army.AddHero(std::make_unique<Warrior>("warrior"));
    army.AddHero(std::make_unique<Shield>("shield"));
    army.AddHero(std::make_unique<Cleric>("cleric"));
    

    BattleField battlefield(army);

    while (true)
    {
        // 我方行动
        std::vector<Unit*> heroes = army.AliveOf(1);

        for (Unit* hero : heroes)
        {
            hero->OnTurn(battlefield);
        }

        // 敌军全灭
        if (army.AliveOf(0).empty())
        {
            break;
        }

        // 敌方行动
        std::vector<Unit*> enemies = army.AliveOf(0);

        for (Unit* enemy : enemies)
        {
            enemy->OnTurn(battlefield);
        }

        // 我军全灭
        if (army.AliveOf(1).empty())
        {
            break;
        }
    }
}

}// namespace abyss
