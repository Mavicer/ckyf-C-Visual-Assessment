#include "battle.h"
#include "army_manager.h"
#include "enemy.h"
#include "robot.h"
#include "report.h"
#include "stages.h"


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
    {
        army_.AddEnemy(unit);
    }

    void Petrify(const std::string& unit_id, int turns) override
    {
        Msg(unit_id + " 被石化，持续 " 
            + std::to_string(turns) + " 回合");
    }
};

bool RunBattle(ArmyManager& army)
{
    BattleField battlefield(army);

    while (true)
    {
        // 我方行动
        std::vector<Unit*> heroes = army.AliveOf(true);

        for (Unit* hero : heroes)
        {
            hero->OnTurn(battlefield);
        }

        // 敌军全灭，我方胜利
        if (army.AliveOf(false).empty())
        {
            return true;
        }

        // 敌方行动
        std::vector<Unit*> enemies = army.AliveOf(false);

        for (Unit* enemy : enemies)
        {
            enemy->OnTurn(battlefield);
        }

        // 我军全灭，我方失败
        if (army.AliveOf(true).empty())
        {
            return false;
        }
    }
}

void RunAllStages()
{
    StageMark(1, "腐化前哨");

    ArmyManager army1;

    Stage1(army1);
    SpawnHeroes(army1);

    if (RunBattle(army1) == false)
    {
        return;
    }

    //-----------------------------------

    StageMark(2, "深渊召唤");

    ArmyManager army2;

    Stage2(army2);
    SpawnHeroes(army2);
    
    if (RunBattle(army2) == false)
    {
        return;
    }

    //-----------------------------------
    
    StageMark(3, "深渊巨龙");

    ArmyManager army3;

    Stage3(army3);
    SpawnHeroes(army3);
    
    if (RunBattle(army3) == false)
    {
        return;
    }    
}

}// namespace abyss
