#include "robot.h"
#include "enemy.h"
#include "report.h"

namespace abyss {

// 在这里实现三个我方单位

    int Warrior::TakeDamage(int damage)
    {
        if(armor_ > damage)
        {return 0;}
        else
        {const int actual = std::min(damage - armor_,hp_);
        hp_ -= actual;
        return actual;}
    }

    void Warrior::OnTurn(BattleContext& ctx)
    {
        std::vector<Unit*> enemies = ctx.AliveOf(0);
        
        if (enemies.empty())
        {
            return;
        }

        Unit* target = enemies[0];

        if(target != nullptr)
        {
            int damage = target->TakeDamage(Power());

            Attack(Id(),target->Id(),damage);

            if(target->Alive() == 0)
            {
                Die(target->Id());
            }
        }
    }
    
    
    int Shield::TakeDamage(int damage)
    {
        if(armor_ > damage)
        {return 0;}
        else
        {const int actual = std::min(damage - armor_,hp_);
        hp_ -= actual;
        return actual;}
    }

    void Shield::OnTurn(BattleContext& ctx)
    {
        std::vector<Unit*> enemies = ctx.AliveOf(0);
        
        if (enemies.empty())
        {
            return;
        }

        Unit* target = enemies[0];
        
        if(target != nullptr)
        {
            int damage = target->TakeDamage(Power());

            Attack(Id(),target->Id(),damage);

            if(target->Alive() == 0)
            {
                Die(target->Id());
            }
        }
    }

    void Cleric::OnTurn(BattleContext& ctx)
    { 
        std::vector<Unit*> heroes = ctx.AliveOf(1);
        //创建一个成员类型和函数返回值类型一致的动态数组（std::vector<class Unit*>）
        //右侧调用“找活单位”函数，1就是英雄方，0就是怪物方

        Unit *target_1 = nullptr; //准备一个治疗目标

        for(Unit *hero : heroes)
        {
            if(hero == this || hero->Hp() >= hero->MaxHp())
            {continue;}
            if(target_1 == nullptr ||
                target_1->Hp() > hero->Hp())
            {target_1 = hero;}
        }
        if(target_1 != nullptr)
        target_1->Heal(15);
    }
};
    
  // namespace abyss
