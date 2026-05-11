#include "Character.h"
#include <iostream>

Character::Character(const std::string &name, int32_t HP, int32_t maxHP, const Vector2 &pos, float moveSpeed)
    : mName(name), mHealth(HP, maxHP), mInventory(), mMovement(pos, moveSpeed)
{
}

void Character::TakeDamage(int32_t amount)
{
    mHealth.TakeDamage(amount);
}

void Character::TakeHeal(int32_t amount)
{
    mHealth.TakeHeal(amount);
}

bool Character::IsDead() const
{
    return mHealth.IsDead();
}

void Character::Move(const Vector2 &targetPos, float deltaTime)
{
    mMovement.Move(targetPos, deltaTime);
}

MovementComponent &Character::GetMovement()
{
    return mMovement;
}

const MovementComponent &Character::GetMovement() const
{
    return mMovement;
}

InventoryComponent &Character::GetInventory()
{
    return mInventory;
}

const InventoryComponent &Character::GetInventory() const
{
    return mInventory;
}

void Character::PrintStatus() const
{
    std::cout << "[" << mName << "]'s status.\n";
    mHealth.PrintStatus();
    mMovement.GetPosition().PrintVector("Position");
}
