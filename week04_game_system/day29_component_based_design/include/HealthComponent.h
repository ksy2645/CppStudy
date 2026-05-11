#pragma once
#include <cstdint>

class HealthComponent
{
public:
    HealthComponent(int32_t HP, int32_t maxHP);

    void TakeDamage(int32_t amount);
    void TakeHeal(int32_t amount);
    bool IsDead() const;
    int32_t GetHP() const;
    int32_t GetMaxHP() const;
    void PrintStatus() const;

private:
    int mHP;
    int mMaxHP;
};