// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss 
{
// 卡尔文 ------------------------------------------------
class Warrior : public Unit
{
private:
    int armor_;
public:
    Warrior(std::string id):
    Unit(id,"卡尔文",150,24),armor_(2){}

    bool IsHero() const override { return 1; }
    int Power() const override  { return atk_; }

    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

// 布莱恩 ------------------------------------------------
class Shield : public Unit
{
private:
    int armor_;    
public:
    Shield(std::string id):
    Unit(id,"布莱恩",180,11),armor_(4){}

    bool IsHero() const override { return 1; }
    int Power() const override  { return atk_; }

    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

// 艾琳 ------------------------------------------------
class Cleric : public Unit
{
public:
    Cleric(std::string id):
    Unit(id,"艾琳",130,4){}

    bool IsHero() const override { return 1; }
    int Power() const override  { return atk_; }

    void OnTurn(BattleContext& ctx);
    //按照要求，艾琳不攻击，因此不存在TakeDamage函数
};


}  // namespace abyss

#endif  // ROBOT_H_