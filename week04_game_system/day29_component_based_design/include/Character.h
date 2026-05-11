#pragma once

#include <string>
#include <cstdint>
#include "HealthComponent.h"
#include "InventoryComponent.h"
#include "MovementComponent.h"

class Character
{
public:
    Character(const std::string &name, int32_t HP, int32_t maxHP, const Vector2 &pos, float moveSpeed);

    void TakeDamage(int32_t amount);
    void TakeHeal(int32_t amount);
    bool IsDead() const;
    void Move(const Vector2 &targetPos, float deltaTime);

    MovementComponent &GetMovement();
    const MovementComponent &GetMovement() const;
    InventoryComponent &GetInventory();
    const InventoryComponent &GetInventory() const;

    void PrintStatus() const;

private:
    std::string mName;
    HealthComponent mHealth;
    InventoryComponent mInventory;
    MovementComponent mMovement;
};