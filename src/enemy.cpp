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

            // 先默认指向第一个英雄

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

            Attack(Id(), target->Id(), damage); //report

            if (target->Alive() == 0)
            {
                Die(target->Id());
            }
        }

        if (turn_count_ > 1 && (turn_count_ - 1) % 4 == 0)
        {
            std::vector<Unit*> heroes = ctx.AliveOf(1);

            Unit* target = nullptr;

            for (Unit* hero : heroes)
            {
                if (target == nullptr || hero->Hp() > target->Hp())
                {
                    target = hero;
                }
            }

            if (target != nullptr)
            {
                ctx.Petrify(target->Id(), 2);
            }
        }
    }

    int Dragon::TakeDamage(int damage)
    {
        const int actual = std::min(
            int(damage * (1 - physical_resistance_)), hp_);

        hp_ -= actual;
        return actual;
    }

//----------------------------------------------------

    void Soul::OnTurn(BattleContext& ctx)
    {
        std::vector<Unit*> heroes_1 = ctx.AliveOf(1);

        for(Unit* hero : heroes_1)
        {
            int damage = hero -> Unit::TakeDamage(20);

            Attack(Id(), hero->Id(), damage);

            if (!hero->Alive())
            {
                Die(hero->Id());
            }
        }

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
        const int actual = std::min(int(damage * 0.7),hp_);
        hp_ -= actual;
        return actual;
    }

}  // namespace abyss
