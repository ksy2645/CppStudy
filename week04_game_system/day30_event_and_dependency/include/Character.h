#pragma once

#include <string>
#include <cstdint>
#include "HealthComponent.h"
#include "InventoryComponent.h"
#include "BattleLog.h"

class Character
{
public:
    Character(const std::string &name, int32_t HP, int32_t maxHP);

    void TakeDamage(int32_t amount);
    void Heal(int32_t amount);
    bool IsDead() const;
    void BindHealthEvents(BattleLog &battleLog);
    void BindInventoryEvents(BattleLog &invenLog);

    const std::string &GetName() const;
    HealthComponent &GetHealth();
    const HealthComponent &GetHealth() const;
    InventoryComponent &GetInventory();
    const InventoryComponent &GetInventory() const;

    void PrintStatus() const;

private:
    std::string mName;
    HealthComponent mHealth;
    InventoryComponent mInventory;
};