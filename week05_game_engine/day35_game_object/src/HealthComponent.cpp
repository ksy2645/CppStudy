#include "HealthComponent.h"

HealthComponent::HealthComponent(int32_t hp, int32_t maxHp)
    : mHP(hp), mMaxHP(maxHp)
{
    if (mMaxHP <= 0)
    {
        mMaxHP = 1;
    }

    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }
}

void HealthComponent::Update(float deltaTime)
{
    // noop
}

void HealthComponent::TakeDamage(int32_t amount)
{
    if (amount <= 0)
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

void HealthComponent::Heal(int32_t amount)
{
    if (amount <= 0)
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
    return 0 == mHP;
}

int32_t HealthComponent::GetHP() const
{
    return mHP;
}

int32_t HealthComponent::GetMaxHP() const
{
    return mMaxHP;
}
