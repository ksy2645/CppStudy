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
    else if (mHP < 0)
    {
        mHP = 0;
    }
}

void HealthComponent::TakeDamage(int32_t amount)
{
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
        NotifyDamaged(oldHP, amount);
        if (0 == mHP)
        {
            NotifyDied();
        }
    }
}

void HealthComponent::Heal(int32_t amount)
{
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
        NotifyHealed(oldHP, amount);
    }
}

bool HealthComponent::IsDead() const
{
    return (0 == mHP);
}

bool HealthComponent::IsFullHP() const
{
    return mHP == mMaxHP;
}

void HealthComponent::SetHP(int32_t hp)
{
    mHP = hp;
    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }
    else if (mHP < 0)
    {
        mHP = 0;
    }
}

int32_t HealthComponent::GetHP() const
{
    return mHP;
}

void HealthComponent::SetMaxHP(int32_t maxHp)
{
    mMaxHP = maxHp;
    if (mMaxHP <= 0)
    {
        mMaxHP = 1;
    }
}

int32_t HealthComponent::GetMaxHP() const
{
    return mMaxHP;
}

int32_t HealthComponent::AddOnDamaged(const DamagedCallback &callback)
{
    mOnDamagedCallbacks.push_back(callback);
    return mOnDamagedCallbacks.size() - 1;
}

void HealthComponent::RemoveOnDamaged(int32_t handle)
{
    if (handle < 0 || mOnDamagedCallbacks.size() <= handle)
    {
        return;
    }
    mOnDamagedCallbacks[handle] = nullptr;
}

int32_t HealthComponent::AddOnHealed(const HealedCallback &callback)
{
    mOnHealedCallbacks.push_back(callback);
    return mOnHealedCallbacks.size() - 1;
}

void HealthComponent::RemoveOnHealed(int32_t handle)
{
    if (handle < 0 || mOnHealedCallbacks.size() <= handle)
    {
        return;
    }
    mOnHealedCallbacks[handle] = nullptr;
}

int32_t HealthComponent::AddOnDied(const DiedCallback &callback)
{
    mOnDiedCallbacks.push_back(callback);
    return mOnDiedCallbacks.size() - 1;
}

void HealthComponent::RemoveOnDied(int32_t handle)
{
    if (handle < 0 || mOnDiedCallbacks.size() <= handle)
    {
        return;
    }
    mOnDiedCallbacks[handle] = nullptr;
}

void HealthComponent::NotifyDamaged(int32_t oldHP, int32_t amount)
{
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
    for (const HealedCallback &callback : mOnHealedCallbacks)
    {
        if (callback)
        {
            callback(oldHP, mHP, mMaxHP, amount);
        }
    }
}

void HealthComponent::NotifyDied()
{
    for (const DiedCallback &callback : mOnDiedCallbacks)
    {
        if (callback)
        {
            callback();
        }
    }
}
