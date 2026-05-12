#include "Character.h"
#include <iostream>

Character::Character(const std::string &name, int32_t HP, int32_t maxHP)
    : mName(name), mHealth(HP, maxHP)
{
}

void Character::TakeDamage(int32_t amount)
{
    mHealth.TakeDamage(amount);
}

void Character::Heal(int32_t amount)
{
    mHealth.Heal(amount);
}

bool Character::IsDead() const
{
    return mHealth.IsDead();
}

void Character::BindHealthEvents(BattleLog &battleLog)
{
    mHealth.SetOnHealthChanged(
        [&battleLog, this](int32_t oldHP, int32_t currentHP, int32_t maxHP)
        {
            battleLog.AddLog("[" + mName + "]'s HP: " + std::to_string(oldHP) + "->" + std::to_string(currentHP) + "/" + std::to_string(maxHP));
        });

    mHealth.SetOnDamaged(
        [&battleLog, this](int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)
        {
            battleLog.AddLog("[" + mName + "] take Damage " + std::to_string(amount));
        });

    mHealth.SetOnHealed(
        [&battleLog, this](int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)
        {
            battleLog.AddLog("[" + mName + "] take Heal " + std::to_string(amount));
        });

    mHealth.SetOnDeath(
        [&battleLog, this]()
        {
            battleLog.AddLog("[" + mName + "] is Dead.");
        });
}

void Character::BindInventoryEvents(BattleLog &invenLog)
{
    mInventory.SetOnAdded(
        [&invenLog, this](itemID itemId, itemCount count)
        {
            invenLog.AddLog("[" + mName + "] added item. itemID: " + std::to_string(itemId) + ", count: " + std::to_string(count));
        });
    mInventory.SetOnRemoved(
        [&invenLog, this](itemID itemId, itemCount count)
        {
            invenLog.AddLog("[" + mName + "] removed item. itemID: " + std::to_string(itemId) + ", count: " + std::to_string(count));
        });
}

const std::string &Character::GetName() const
{
    return mName;
}

HealthComponent &Character::GetHealth()
{
    return mHealth;
}

const HealthComponent &Character::GetHealth() const
{
    return mHealth;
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
}
