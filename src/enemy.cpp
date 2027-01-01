#include "enemy.h"
#include <algorithm>
#include "report.h"
#include <string>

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

    std::vector<Unit*> enemies = ctx.AliveOf(0);

    Unit *target_1 = nullptr; //准备一个治疗目标

        for(Unit *enemy : enemies)
        {
            if(enemy == this)
            {continue;}

            if(enemy->Hp() >= enemy->MaxHp())
            {continue;}

            if(target_1 == nullptr ||
                target_1->Hp() > enemy->Hp())
            {target_1 = enemy;}
        }
        if(target_1 != nullptr)
        target_1->Heal(14);

    turn_count_++;

    std::vector<Unit*> enemies_1 = ctx.AliveOf(0);

    if (turn_count_ % 3 == 0)
    {
        if (enemies_1.size() < 5)
        {
            summon_count_++;
            //std::make_shared<Ss>("skel");
            ctx.SpawnEnemyUnit(std::make_shared<Ss>
                ("skel"+std::to_string(summon_count_)));
        }
    }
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

    void Dragon::OnTurn(BattleContext& ctx)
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

    int Dragon::TakeDamage(int damage)
    {
        const int actual = std::min(damage,hp_);
        hp_ -= actual;
        return actual;
    }

//----------------------------------------------------

    void Soul::OnTurn(BattleContext& ctx)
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

    int Soul::TakeDamage(int damage)
    {
        const int actual = std::min(damage,hp_);
        hp_ -= actual;
        return actual;
    }

}  // namespace abyss
