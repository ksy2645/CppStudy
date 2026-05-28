#pragma once

#include "Component.h"

#include <cstdint>

class HealthComponent : public Component
{
public:
    HealthComponent(int32_t hp, int32_t maxHp);

    void Update(float deltaTime) override;

    void TakeDamage(int32_t amount);
    void Heal(int32_t amount);
    bool IsDead() const;

    int32_t GetHP() const;
    int32_t GetMaxHP() const;

private:
    int32_t mHP;
    int32_t mMaxHP;
};