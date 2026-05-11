#include "HealthComponent.h"

#include <iostream>

HealthComponent::HealthComponent(int32_t HP, int32_t maxHP)
    : mHP(HP), mMaxHP(maxHP)
{
    if (mMaxHP <= 0)
    {
        mMaxHP = 1;
    }

    if (mHP < 0)
    {
        mHP = 0;
    }
    else if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }
}

void HealthComponent::TakeDamage(int32_t amount)
{
    if (IsDead())
    {
        return;
    }

    if (amount < 0)
    {
        amount = 0;
    }

    if (0 == amount)
    {
        return;
    }

    mHP -= amount;

    if (mHP < 0)
    {
        mHP = 0;
    }
}

void HealthComponent::TakeHeal(int32_t amount)
{
    if (IsDead())
    {
        return;
    }

    if (amount < 0)
    {
        amount = 0;
    }

    if (0 == amount)
    {
        return;
    }

    mHP += amount;

    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }
}

bool HealthComponent::IsDead() const
{
    return (mHP <= 0);
}

int32_t HealthComponent::GetHP() const
{
    return mHP;
}

int32_t HealthComponent::GetMaxHP() const
{
    return mMaxHP;
}

void HealthComponent::PrintStatus() const
{
    std::cout << "HP: " << mHP << "/" << mMaxHP;
    if (IsDead())
    {
        std::cout << "(DEAD)";
    }
    std::cout << '\n';
}
