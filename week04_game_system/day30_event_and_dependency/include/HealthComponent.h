#pragma once
#include <cstdint>
#include <functional>
#include <vector>

class HealthComponent
{
public:
    using HealthChangedCallback = std::function<void(int32_t oldHP, int32_t currentHP, int32_t maxHP)>;
    using DamagedCallback = std::function<void(int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)>;
    using HealedCallback = std::function<void(int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)>;
    using DeathCallback = std::function<void()>;

public:
    HealthComponent(int32_t HP, int32_t maxHP);

    void TakeDamage(int32_t amount);
    void Heal(int32_t amount);
    bool IsDead() const;
    int32_t GetHP() const;
    int32_t GetMaxHP() const;

    void SetOnHealthChanged(const HealthChangedCallback &callback);
    size_t AddOnHealthChanged(const HealthChangedCallback &callback);
    void RemoveOnHealthChanged(size_t handle);
    void SetOnDamaged(const DamagedCallback &callback);
    size_t AddOnDamaged(const DamagedCallback &callback);
    void RemoveOnDamaged(size_t handle);
    void SetOnHealed(const HealedCallback &callback);
    size_t AddOnHealed(const HealedCallback &callback);
    void RemoveOnHealed(size_t handle);
    void SetOnDeath(const DeathCallback &callback);
    size_t AddOnDeath(const DeathCallback &callback);
    void RemoveOnDeath(size_t handle);

    void PrintStatus() const;

private:
    void NotifyHealthChanged(int32_t oldHP);
    void NotifyDamaged(int32_t oldHP, int32_t amount);
    void NotifyHealed(int32_t oldHP, int32_t amount);
    void NotifyDeath();

private:
    int mHP;
    int mMaxHP;

    // HealthChangedCallback mOnHealthChanged;
    std::vector<HealthChangedCallback> mOnHealthChangedCallbacks;
    // DamagedCallback mOnDamaged;
    std::vector<DamagedCallback> mOnDamagedCallbacks;
    // HealedCallback mOnHealed;
    std::vector<HealedCallback> mOnHealedCallbacks;
    // DeathCallback mOnDeath;
    std::vector<DeathCallback> mOnDeathCallbacks;
};