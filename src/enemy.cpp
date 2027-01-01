#include "enemy.h"
#include <algorithm>
#include "report.h"

namespace abyss {

// 在这里实现所有敌人类型
int Goblin::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

void Goblin::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> heroes = ctx.AliveOf(1);

    if (heroes.empty())
    {return;}

    // 先默认指向第一个英雄
    Unit* target = heroes[0];

    // 如果盾手还活着，优先攻击盾手
    for (Unit* hero : heroes)
    {
        if (hero->Id() == "shield")
        {
            target = hero;
            break;
        }
    }

    // 执行攻击
    int damage = target->TakeDamage(Power());

    Attack(Id(), target->Id(), damage); //report

    if (target->Alive() == 0)
    {
        Die(target->Id());
    }
}

//----------------------------------------------------
    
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

    // 先默认指向第一个英雄
    Unit* target = heroes[0];

    // 如果盾手还活着，优先攻击盾手
    for (Unit* hero : heroes)
    {
        if (hero->Id() == "shield")
        {
            target = hero;
            break;
        }
    }

    // 执行攻击
    int damage = target->TakeDamage(Power());

    Attack(Id(), target->Id(), damage); //report

    if (target->Alive() == 0)
    {
        Die(target->Id());
    }
}

//----------------------------------------------------

int Mage::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

void Mage::OnTurn(BattleContext& ctx)
{
    (void)ctx;
}

//----------------------------------------------------

int Ss::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

void Ss::OnTurn(BattleContext& ctx)
{
    (void)ctx;
}

//----------------------------------------------------

int Sg::TakeDamage(int damage)
{
    const int actual = std::min(int(damage*(1 - physical_resistance_)),hp_);
    hp_ -= actual;
    return actual;
}

void Sg::OnTurn(BattleContext& ctx)
{
    (void)ctx;
}

//----------------------------------------------------



}  // namespace abyss
