#pragma once

#include <cstdint>
#include <vector>
#include <functional>

class HealthComponent
{
public:
    using DamagedCallback = std::function<void(int32_t oldHP, int32_t hp, int32_t maxHP, int32_t amount)>;
    using HealedCallback = std::function<void(int32_t oldHP, int32_t hp, int32_t maxHP, int32_t amount)>;
    using DiedCallback = std::function<void()>;

public:
    HealthComponent(int32_t hp, int32_t maxHp);

    void TakeDamage(int32_t amount);
    void Heal(int32_t amount);
    bool IsDead() const;
    bool IsFullHP() const;

    void SetHP(int32_t hp);
    int32_t GetHP() const;
    void SetMaxHP(int32_t maxHp);
    int32_t GetMaxHP() const;

    // callbacks
    int32_t AddOnDamaged(const DamagedCallback &callback);
    void RemoveOnDamaged(int32_t handle);
    int32_t AddOnHealed(const HealedCallback &callback);
    void RemoveOnHealed(int32_t handle);
    int32_t AddOnDied(const DiedCallback &callback);
    void RemoveOnDied(int32_t handle);
    //
private:
    void NotifyDamaged(int32_t oldHP, int32_t amount);
    void NotifyHealed(int32_t oldHP, int32_t amount);
    void NotifyDied();

private:
    int32_t mHP;
    int32_t mMaxHP;

    std::vector<DamagedCallback> mOnDamagedCallbacks;
    std::vector<HealedCallback> mOnHealedCallbacks;
    std::vector<DiedCallback> mOnDiedCallbacks;
};