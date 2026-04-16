#include <iostream>

#include "Monster.h"

Monster::Monster(const std::string &name, int64_t hp, int64_t maxHp, int64_t attackPower)
    : Entity(name, hp, maxHp, attackPower, EntityType::Monster)
{
}

void Monster::Act()
{
    std::cout << mName << " growls.\n";
}

void Monster::Attack(Entity &target)
{
    if (target.GetType() != EntityType::Player)
    {
        return;
    }

    std::cout << mName << " attacks " << target.GetName() << ".\n";
    target.TakeDamage(mAttackPower);
}
