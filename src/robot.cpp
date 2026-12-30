#include "robot.h"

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
    
    int Shield::TakeDamage(int damage)
    {
        if(armor_ > damage)
        {return 0;}
        else
        {const int actual = std::min(damage - armor_,hp_);
        hp_ -= actual;
        return actual;}
    }

    void Cleric::OnTurn(BattleContext& ctx)
    { 
        std::vector<Unit*> heroes = ctx.AliveOf(1);
        //创建一个成员类型和函数返回值类型一致的动态数组（std::vector<class Unit*>）
        //右侧调用“找活单位”函数，1就是英雄方，0就是怪物方

        Unit *target = nullptr; //准备一个治疗目标

        for(Unit *hero : heroes)
        {
            if(hero == this || hero->Hp() >= hero->MaxHp())
            {continue;}
            if(target == nullptr || target->Hp() > hero->Hp())
            {target = hero;}
        }
        if(target != nullptr)
        target->Heal(15);
    }
};


  // namespace abyss
