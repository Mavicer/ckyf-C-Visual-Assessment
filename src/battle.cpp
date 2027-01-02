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
    std::string petrified_id_;  //石化对象
    int petrified_num_ = 0;     //石化剩余回合数

public:
    //构造函数，创建战场
    BattleField(ArmyManager& army) : army_(army) {}

    std::vector<Unit*> AliveOf(bool hero_side) override
        { return army_.AliveOf(hero_side); }  //借用army里的函数

    void SpawnEnemy(const std::string& id,const std::string& name,
        int hp, int atk) override {}

    void SpawnEnemyUnit(std::shared_ptr<Unit> unit) override
        { army_.AddEnemy(unit); }   //借用army里的函数

    //这个函数只进行石化参数的初始化以及事件输出，具体实现在下一条函数SkipTurn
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
        { return 0; }
    }

    //该函数获取的剩余石化回合数交给艾琳判断是否应该净化（仍然在battle.cpp中实现）
    int GetPetrified_num() const
    { return petrified_num_; }    

    //净化函数：剩余石化回合数清零
    void Clean()
    { petrified_num_ = 0; }
};


//使用引用，直接操作战场而不是复制一个再操作
bool RunBattle(ArmyManager& army)   
{
    //构造函数创建战场（叫battlefield）
    BattleField battlefield(army); 

    //检查是否出现过龙灵
    bool once_soul = 0;   

    while (true)    
    {
        //若有龙，每一回合一开始就完成切换，调用负责处理回合开始事务的BeginTurn
        for (Unit* enemy : army.AliveOf(0))
        {
            if (enemy->Id() == "dragon")
            {
                ((Dragon*)enemy)->BeginTurn(battlefield);
                break;
            }
        }

        std::vector<Unit*> enemies_0 = army.AliveOf(0);
        std::vector<Unit*> heroes_0 = army.AliveOf(1);

        for (Unit* enemy :enemies_0)
        {
            if(enemy->Id() == "soul")
            {
                once_soul = 1;  //出现龙灵了！
                break;
            }
        }

        //出现龙灵后，精灵的祝福
        if (once_soul == 1)
        {
            for (Unit* hero : heroes_0)
            { hero->Heal(12); }
        }

// 我方行动 -----------------------------------------------------

        std::vector<Unit*> heroes = army.AliveOf(true);

        for (Unit* hero : heroes)
        {
            if (battlefield.SkipTurn(hero->Id()))
            { continue; }   //若轮到被石化的英雄，跳过这一轮

            if (hero->Id() == "cleric" && battlefield.GetPetrified_num() > 0)
            {
                battlefield.Clean();
                continue;   //净化后艾琳本回合不治疗直接跳过
            }
            hero->OnTurn(battlefield);
        }

        // 敌军全灭?那我方胜利
        if (army.AliveOf(0).empty())
        {return true;}

// 敌方行动 -----------------------------------------------------
        
        std::vector<Unit*> enemies = army.AliveOf(false);

        for (Unit* enemy : enemies)
        { enemy->OnTurn(battlefield); }

        // 我军全灭?那我方失败
        if (army.AliveOf(1).empty())
        {return false;}
    }
}



void RunAllStages()
{
    StageMark(1, "腐化前哨");

    ArmyManager army1;

    Stage1(army1);

    if (RunBattle(army1) == false)
    {return;}

    //-----------------------------------

    StageMark(2, "深渊召唤");

    ArmyManager army2;

    Stage2(army2);
    
    if (RunBattle(army2) == false)
    {return;}

    //-----------------------------------
    
    StageMark(3, "深渊巨龙");

    ArmyManager army3;

    Stage3(army3);

    if (RunBattle(army3) == false)
    {std::cout << "LOSE\n";}
    else
    {std::cout << "WIN\n";}

    }
}// namespace abyss
