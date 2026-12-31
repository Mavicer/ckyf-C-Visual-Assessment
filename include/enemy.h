// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型
class Goblin : public Unit
{
private:
    double physical_resistance_;
public:
    Goblin(std::string id):
    Unit(id,"哥布林",55,16),physical_resistance_(0){}

    bool IsHero() const override
    { return 0; }
    int Power() const override 
    { return atk_; }
    void OnTurn(BattleContext& ctx) override
    { (void)ctx; }

    int TakeDamage(int damage) override;
};

class SkeletonArcher : public Unit
{
private:
    double physical_resistance_;
public:
    SkeletonArcher(std::string id):
    Unit(id,"骷髅弓箭手",40,12),physical_resistance_(0){}

    bool IsHero() const override
    { return 0; }
    int Power() const override 
    { return atk_; }
    void OnTurn(BattleContext& ctx) override
    { (void)ctx; }

    int TakeDamage(int damage) override;
};

}  // namespace abyss

#endif  // ENEMY_H_
