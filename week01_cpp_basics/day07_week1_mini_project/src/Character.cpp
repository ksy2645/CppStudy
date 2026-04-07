#include <iostream>
#include <string>
#include <stddef.h>
#include <stdint.h>

#include "Character.h"
#include "WeaponData.h"

// std::string mName;
// int64_t mCurrentHP;
// int64_t mMaxHP;
// uint32_t mBaseAttackPower;
// WeaponData *mEquippedWeapon;

Character::Character(const std::string &name, int64_t currentHP, int64_t maxHP, uint32_t baseAttackPower, const WeaponData *equippedWeapon)
    : mName(name), mCurrentHP(currentHP), mMaxHP(maxHP), mBaseAttackPower(baseAttackPower), mEquippedWeapon(equippedWeapon)
{
    mMaxHP = (mMaxHP > 0) ? mMaxHP : 1;
    mCurrentHP = (mCurrentHP > mMaxHP) ? mMaxHP : mCurrentHP;
    mBaseAttackPower = (mBaseAttackPower > 0) ? mBaseAttackPower : 1;
}

void Character::SetWeapon(const WeaponData *weapon)
{
    mEquippedWeapon = weapon;
}

void Character::PrintStatus() const
{
    std::cout << "Name: " << mName << '\n';
    std::cout << "HP: " << mCurrentHP << "/" << mMaxHP << '\n';
    std::cout << "Base Attack Power: " << mBaseAttackPower << '\n';
    if (mEquippedWeapon != nullptr)
    {
        std::cout << "Equipped Weapon:\n";
        PrintWeaponData(*mEquippedWeapon);
    }
    else
    {
        std::cout << "Equipped Weapon: None\n";
    }
}

void Character::PrintAttackPowerStatistics() const
{
    std::cout << "Character Base Attack Power: " << mBaseAttackPower << '\n';
    if (mEquippedWeapon != nullptr)
    {
        std::cout << "Character EquippedWeapon Attack Power: " << mEquippedWeapon->AttackPower << '\n';
    }

    std::cout << "Character Final Attack Power: " << GetAttackPower() << '\n';
}

uint32_t Character::GetAttackPower() const
{
    uint32_t totalAttackPower = mBaseAttackPower;
    if (mEquippedWeapon != nullptr)
    {
        totalAttackPower += mEquippedWeapon->AttackPower;
    }
    return totalAttackPower;
}