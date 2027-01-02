#include "enemy.h"
#include <algorithm>
#include "report.h"
#include <string>

namespace abyss {

// 哥布林 ---------------------------------------------------
int Goblin::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

void Goblin::OnTurn(BattleContext& ctx)
{   
    //找到所有活着的英雄加入heroes队列
    std::vector<Unit*> heroes = ctx.AliveOf(1); 

    if (heroes.empty())
    { return; }

    // 先默认指向第一个英雄
    Unit* target = heroes[0];

    // 如果盾手还活着，优先攻击盾手
    for (Unit* hero : heroes)
    {
        if (hero->Id() == "shield")
        {
            target = hero;  //找到盾手了，目标切换到盾手
            break;  //结束查找
        }
    }

    // 执行攻击
    int damage = target->TakeDamage(Power());

    Attack(Id(), target->Id(), damage); //默认的report

    //正在打的目标倒下了，播报默认死亡信息
    if (target->Alive() == 0)
    {
        Die(target->Id());
    }
}

// 骷髅弓箭手 ---------------------------------------------------
    
int SkeletonArcher::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

void SkeletonArcher::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> heroes = ctx.AliveOf(1);
    if (heroes.empty())
    {return;}
    Unit* target = heroes[0];
    for (Unit* hero : heroes)
    {
        if (hero->Id() == "shield")
        {
            target = hero;
            break;
        }
    }
    int damage = target->TakeDamage(Power());
    Attack(Id(), target->Id(), damage); 
    if (target->Alive() == 0)
    { Die(target->Id()); }
}

// 深渊法师 ---------------------------------------------------

int Mage::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

void Mage::OnTurn(BattleContext& ctx)
{
    turn_count_++;

// 召唤
    std::vector<Unit*> enemies_0 = ctx.AliveOf(0);

    if (turn_count_ % 3 == 0)
    {
        if (enemies_0.size() < 5)   //检查场上敌军人数
        {
            summon_count_++; //编号
            ctx.SpawnEnemyUnit(std::make_shared<Ss>
                ("skel"+std::to_string(summon_count_)));
        }
    }


// 攻击
    std::vector<Unit*> heroes = ctx.AliveOf(1);
    if (heroes.empty())
    {return;}
    Unit* target = heroes[0];
    for (Unit* hero : heroes)
    {
        if (hero->Id() == "shield")
        {
            target = hero;
            break;
        }
    }
    int damage = target->TakeDamage(Power());
    Attack(Id(), target->Id(), damage); 
    if (target->Alive() == 0)
    { Die(target->Id()); }


// 治疗
    std::vector<Unit*> enemies_1 = ctx.AliveOf(0);
    
    Unit *target_1 = nullptr; //准备一个治疗目标

    for(Unit *enemy : enemies_1)
    {
        if(enemy == this)
        {continue;} //不治自己
        if(enemy->Hp() >= enemy->MaxHp())
        {continue;} //不治满血
        if(target_1 == nullptr || target_1->Hp() > enemy->Hp())
        {target_1 = enemy;} //找到比当前预备治疗对象还要残血的同伙更新对象
    }
    if(target_1 != nullptr)
    target_1->Heal(14);
}

// 骨甲卫士 ---------------------------------------------------

int Ss::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

void Ss::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> heroes = ctx.AliveOf(1);
    if (heroes.empty())
    {return;}
    Unit* target = heroes[0];
    for (Unit* hero : heroes)
    {
        if (hero->Id() == "shield")
        {
            target = hero;
            break;
        }
    }
    int damage = target->TakeDamage(Power());
    Attack(Id(), target->Id(), damage); 
    if (target->Alive() == 0)
    { Die(target->Id()); }
}

// 召唤骷髅 ---------------------------------------------------

int Sg::TakeDamage(int damage)
{
    const int actual = std::min(int(damage*(1 - physical_resistance_)),hp_);
    hp_ -= actual;
    return actual;
}

void Sg::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> heroes = ctx.AliveOf(1);
    if (heroes.empty())
    {return;}
    Unit* target = heroes[0];
    for (Unit* hero : heroes)
    {
        if (hero->Id() == "shield")
        {
            target = hero;
            break;
        }
    }
    int damage = target->TakeDamage(Power());
    Attack(Id(), target->Id(), damage); 
    if (target->Alive() == 0)
    { Die(target->Id()); }
}

// 巨龙 ---------------------------------------------------

//该函数负责处理在每回合开始时需要切换的状态和石化
void Dragon::BeginTurn(BattleContext& ctx)
{
    turn_count_++;

    if (turn_count_ > 1 && (turn_count_ - 1) % 4 == 0)
    {round_count_++;}

    if(round_count_ % 3 == 0)
    {
        //冰霜形态
        physical_resistance_ = 0.5;
        atk_ = int(32 * 0.7);
    }

    if(round_count_ % 3 == 1)
    {
        //烈焰形态
        physical_resistance_ = 0;
        atk_ = int(32 * 1.5);
    }

    if(round_count_ % 3 == 2)
    {
        //岩石形态
        physical_resistance_ = 0.1;
        atk_ = 32;
    }

    if (turn_count_ > 1 && (turn_count_ - 1) % 4 == 0)
    {
        std::vector<Unit*> heroes = ctx.AliveOf(1);

        Unit* target = nullptr;

        for (Unit* hero : heroes)
        {
            if (target == nullptr || hero->Hp() > target->Hp())
            { target = hero; }
        }

        if (target != nullptr)
        {
            ctx.Petrify(target->Id(), 2);
        }
    }                
}

void Dragon::OnTurn(BattleContext& ctx)
{
    if(Hp() <= 90 && soul_time_ > 0)
    {   
        soul_time_--;
        Heal(max_hp_ - hp_);
        ctx.SpawnEnemyUnit(std::make_shared<Soul>("soul"));
    }

    if(soul_time_ == 1)
    {
        std::vector<Unit*> heroes = ctx.AliveOf(1);
        if (heroes.empty())
        {return;}
        Unit* target = heroes[0];
        for (Unit* hero : heroes)
        {
            if (hero->Id() == "shield")
            {
                target = hero;
                break;
            }
        }
        int damage = target->TakeDamage(Power());
        Attack(Id(), target->Id(), damage); 
        if (target->Alive() == 0)
        { Die(target->Id()); }
    }
}

int Dragon::TakeDamage(int damage)
{
    const int actual = std::min(int(damage * (1 - physical_resistance_)), hp_);
    hp_ -= actual;
    return actual;
}

// 龙灵 ---------------------------------------------------

    //这不是普通攻击，是龙灵侵蚀，直接调用基类扣血，没有任何抗性
    void Soul::OnTurn(BattleContext& ctx)
    {
        std::vector<Unit*> heroes = ctx.AliveOf(1);

        for (Unit* hero : heroes)
        {
            int damage = hero->Unit::TakeDamage(20);

            Attack(Id(), hero->Id(), damage);

            if (hero->Alive() == 0)
            {
                Die(hero->Id());
            }
        }
    }

    int Soul::TakeDamage(int damage)
    {
        const int actual = std::min(int(damage * 0.7),hp_);
        hp_ -= actual;
        return actual;
    }

}  // namespace abyss