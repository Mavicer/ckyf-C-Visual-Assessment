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
    std::string petrified_id_;
    int petrified_num_ = 0;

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
        petrified_id_ = unit_id;
        petrified_num_ = turns;
        Msg(unit_id + " 被石化，持续 " + std::to_string(turns) + " 回合");
    }

    bool SkipTurn(const std::string& unit_id)
    {
        if (unit_id == petrified_id_ && petrified_num_ > 0)
        {
            petrified_num_--;
            return 1;
        }
        else
        {
            return 0;
        }
    }

    int GetPetrified_num() const
    {return petrified_num_;}

    void Clean()
    {   
        petrified_num_ = 0;
    }
};

bool RunBattle(ArmyManager& army)
{
    BattleField battlefield(army);
    bool once_soul = 0;

    while (true)
    {
        for (Unit* enemy : army.AliveOf(0))
        {
            if (enemy->Id() == "dragon")
            {
                ((Dragon*)enemy)->BeginTurn(battlefield);
                break;
            }
        }//一开始就完成切换

        std::vector<Unit*> enemies_0 = army.AliveOf(false);
        std::vector<Unit*> heroes_0 = army.AliveOf(true);

        for (Unit* enemy :enemies_0)
        {
            if(enemy->Id() == "soul")
            {
                once_soul = 1;
                break;
            }
        }

        if (once_soul == 1)
        {
            for (Unit* hero : heroes_0)
            {hero->Heal(12);}
        }

        // 我方行动
        std::vector<Unit*> heroes = army.AliveOf(true);

        for (Unit* hero : heroes)
        {
            //如果队伍中有人被石化，跳过该英雄的这一轮并且跳过艾琳的一轮
            //相当于艾琳用一次治疗的机会，减少了一轮英雄石化
            if (battlefield.SkipTurn(hero->Id()))
            {
                continue;
            }

            if (hero->Id() == "cleric" && battlefield.GetPetrified_num() > 0)
            {
                battlefield.Clean();
                continue;
            }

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
        std::cout << "LOSE\n";
        return;
    }

    std::cout << "WIN\n"; 
    }
}// namespace abyss
