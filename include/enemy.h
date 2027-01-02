// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 哥布林 ---------------------------------------------------
class Goblin : public Unit
{
private:
    double physical_resistance_;
public:
    Goblin(std::string id):
    Unit(id,"哥布林",55,16),physical_resistance_(0){}

    bool IsHero() const override { return 0; }
    int Power() const override  { return atk_; }

    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

// 骷髅弓箭手 ---------------------------------------------------
class SkeletonArcher : public Unit
{
private:
    double physical_resistance_;
public:
    SkeletonArcher(std::string id):
    Unit(id,"骷髅弓箭手",40,12),physical_resistance_(0){}

    bool IsHero() const override { return 0; }
    int Power() const override  { return atk_; }
    
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

// 深渊法师 ---------------------------------------------------
class Mage : public Unit
{
private:
    double physical_resistance_;
    int turn_count_;
    //记录召唤骷髅的个数，用来给他们编号
    int summon_count_;  
public:
    Mage(std::string id):
    Unit(id,"深渊法师",130,15),
    physical_resistance_(0),
    turn_count_(0),
    summon_count_(0){}

    bool IsHero() const override { return 0; }
    int Power() const override { return atk_; }

    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

// 骨甲卫士 ---------------------------------------------------
class Sg : public Unit
{
private:
    double physical_resistance_;
public:
    Sg(std::string id):
    Unit(id,"骨甲卫士",75,18),physical_resistance_(0.3){}

    bool IsHero() const override { return 0; }
    int Power() const override  { return atk_; }
    
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

// 召唤骷髅 ---------------------------------------------------
class Ss : public Unit
{
private:
    double physical_resistance_;
public:
    Ss(std::string id):
    Unit(id,"召唤骷髅",35,11),physical_resistance_(0){}

    bool IsHero() const override { return 0; }
    int Power() const override  { return atk_; }
    
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

// 巨龙 ---------------------------------------------------
class Dragon : public Unit
{
private:
    int turn_count_;    //回合统计
    int round_count_;   //形态切换周期统计
    int soul_time_;     //剩余能召唤龙灵的次数，
    double physical_resistance_;
public:
    Dragon(std::string id):
    Unit(id,"深渊巨龙",360,32),
    physical_resistance_(0.5),
    turn_count_(0),
    round_count_(0),
    soul_time_(1){}

    bool IsHero() const override { return 0; }
    int Power() const override { return atk_; }
    
    void OnTurn(BattleContext& ctx) override;
    //新函数，用来处理每回合刚开始龙需要做的事情，比如石化和形态切换
    void BeginTurn(BattleContext& ctx);     
    int TakeDamage(int damage) override;
};

// 龙灵 ---------------------------------------------------
class Soul : public Unit
{
private:
    double physical_resistance_;
public:
    Soul(std::string id):
    Unit(id,"龙灵",90,28),physical_resistance_(0.3){}

    bool IsHero() const override { return 0; }
    int Power() const override  { return atk_; }

    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};

}  // namespace abyss

#endif  // ENEMY_H_
