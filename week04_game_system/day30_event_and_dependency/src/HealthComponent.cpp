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

    const int32_t oldHP = mHP;
    mHP -= amount;

    if (mHP < 0)
    {
        mHP = 0;
    }

    if (oldHP != mHP)
    {
        NotifyHealthChanged(oldHP);
        // allow over damage
        NotifyDamaged(oldHP, amount);
        if (IsDead())
        {
            NotifyDeath();
        }
    }
}

void HealthComponent::Heal(int32_t amount)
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

    const int32_t oldHP = mHP;
    mHP += amount;

    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }

    if (oldHP != mHP)
    {
        NotifyHealthChanged(oldHP);
        // allow over heal
        NotifyHealed(oldHP, amount);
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

void HealthComponent::SetOnHealthChanged(const HealthChangedCallback &callback)
{
    // mOnHealthChanged = callback;
    mOnHealthChangedCallbacks.clear();
    mOnHealthChangedCallbacks.push_back(callback);
}

size_t HealthComponent::AddOnHealthChanged(const HealthChangedCallback &callback)
{
    mOnHealthChangedCallbacks.push_back(callback);
    return mOnHealthChangedCallbacks.size() - 1;
}

void HealthComponent::RemoveOnHealthChanged(size_t handle)
{
    if (mOnHealthChangedCallbacks.size() <= handle)
    {
        return;
    }

    mOnHealthChangedCallbacks[handle] = nullptr;
}

void HealthComponent::SetOnDamaged(const DamagedCallback &callback)
{
    // mOnDamaged = callback;
    mOnDamagedCallbacks.clear();
    mOnDamagedCallbacks.push_back(callback);
}

size_t HealthComponent::AddOnDamaged(const DamagedCallback &callback)
{
    mOnDamagedCallbacks.push_back(callback);
    return mOnDamagedCallbacks.size() - 1;
}

void HealthComponent::RemoveOnDamaged(size_t handle)
{
    if (mOnDamagedCallbacks.size() <= handle)
    {
        return;
    }

    mOnDamagedCallbacks[handle] = nullptr;
}

void HealthComponent::SetOnHealed(const HealedCallback &callback)
{
    // mOnHealed = callback;
    mOnHealedCallbacks.clear();
    mOnHealedCallbacks.push_back(callback);
}

size_t HealthComponent::AddOnHealed(const HealedCallback &callback)
{
    mOnHealedCallbacks.push_back(callback);
    return mOnHealedCallbacks.size() - 1;
}

void HealthComponent::RemoveOnHealed(size_t handle)
{
    if (mOnHealedCallbacks.size() <= handle)
    {
        return;
    }

    mOnHealedCallbacks[handle] = nullptr;
}

void HealthComponent::SetOnDeath(const DeathCallback &callback)
{
    // mOnDeath = callback;
    mOnDeathCallbacks.clear();
    mOnDeathCallbacks.push_back(callback);
}

size_t HealthComponent::AddOnDeath(const DeathCallback &callback)
{
    mOnDeathCallbacks.push_back(callback);
    return mOnDeathCallbacks.size() - 1;
}

void HealthComponent::RemoveOnDeath(size_t handle)
{
    if (mOnDeathCallbacks.size() <= handle)
    {
        return;
    }

    mOnDeathCallbacks[handle] = nullptr;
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

void HealthComponent::NotifyHealthChanged(int32_t oldHP)
{
    // if (mOnHealthChanged)
    // {
    //     mOnHealthChanged(oldHP, mHP, mMaxHP);
    // }

    for (const HealthChangedCallback &callback : mOnHealthChangedCallbacks)
    {
        if (callback)
        {
            callback(oldHP, mHP, mMaxHP);
        }
    }
}

void HealthComponent::NotifyDamaged(int32_t oldHP, int32_t amount)
{
    // if (mOnDamaged)
    // {
    //     mOnDamaged(oldHP, mHP, mMaxHP, amount);
    // }

    for (const DamagedCallback &callback : mOnDamagedCallbacks)
    {
        if (callback)
        {
            callback(oldHP, mHP, mMaxHP, amount);
        }
    }
}

void HealthComponent::NotifyHealed(int32_t oldHP, int32_t amount)
{
    // if (mOnHealed)
    // {
    //     mOnHealed(oldHP, mHP, mMaxHP, amount);
    // }

    for (const HealedCallback &callback : mOnHealedCallbacks)
    {
        if (callback)
        {
            callback(oldHP, mHP, mMaxHP, amount);
        }
    }
}

void HealthComponent::NotifyDeath()
{
    // if (mOnDeath)
    // {
    //     mOnDeath();
    // }

    for (const DeathCallback &callback : mOnDeathCallbacks)
    {
        if (callback)
        {
            callback();
        }
    }
}
