// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的三个我方单位类
class Warrior : public Unit
{
private:
    int armor_;
public:
    Warrior(std::string id):
    Unit(id,"卡尔文",150,24),armor_(2){}

    bool IsHero() const override
    { return 1; }

    int Power() const override 
    { return atk_; }
    void OnTurn(BattleContext& ctx) override
    { (void)ctx; }

    int TakeDamage(int damage) override;
};

class Shield : public Unit
{
private:
    int armor_;    
public:
    Shield(std::string id):
    Unit(id,"布莱恩",180,11),armor_(4){}

    bool IsHero() const override
    { return 1; }

    int Power() const override 
    { return atk_; }
    void OnTurn(BattleContext& ctx) override
    { (void)ctx; }

    int TakeDamage(int damage) override;
};

class Cleric : public Unit
{
public:
    Cleric(std::string id):
    Unit(id,"艾琳",130,4){}

    bool IsHero() const override
    { return 1; }

    int Power() const override 
    { return atk_; }

    void OnTurn(BattleContext& ctx);
};


}  // namespace abyss

#endif  // ROBOT_H_
