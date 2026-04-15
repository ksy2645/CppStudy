#include <iostream>

#include "HealthComponent.h"

HealthComponent::HealthComponent(int64_t hp)
    : mHP(hp)
{
    if (mHP <= 0)
    {
        mHP = 1;
    }
}

void HealthComponent::TakeDamage(int64_t damage)
{
    if (damage <= 0)
    {
        damage = 1;
    }

    mHP = mHP <= damage ? 0 : mHP - damage;
}

void HealthComponent::PrintStatus() const
{
    std::cout << "Hp: " << mHP << '\n';
}
