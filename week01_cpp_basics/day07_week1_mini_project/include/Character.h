#pragma once

#include <string>
#include <stddef.h>
#include <stdint.h>

struct WeaponData;

class Character
{
public:
    Character(const std::string &name, int64_t currentHP, int64_t maxHP, uint32_t baseAttackPower, const WeaponData *equippedWeapon);

    void SetWeapon(const WeaponData *weapon);
    void PrintStatus() const;
    void PrintAttackPowerStatistics() const;
    uint32_t GetAttackPower() const;

private:
    std::string mName;
    int64_t mCurrentHP;
    int64_t mMaxHP;
    uint32_t mBaseAttackPower;
    const WeaponData *mEquippedWeapon;
};