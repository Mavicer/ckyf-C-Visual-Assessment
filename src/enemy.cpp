#include "enemy.h"
#include <algorithm>

namespace abyss {

// 在这里实现所有敌人类型
int Goblin::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}
    
int SkeletonArcher::TakeDamage(int damage)
{
    const int actual = std::min(damage,hp_);
    hp_ -= actual;
    return actual;
}

}  // namespace abyss
