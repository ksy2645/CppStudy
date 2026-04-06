#pragma once

#include <string>
#include <cstdint>
#include <cstddef>

enum class WeaponType : uint8_t
{
    Sword = 0,
    Bow,
    Staff,

    Count
};

enum class ItemGrade : uint8_t
{
    Common = 0,
    Rare,
    Epic,

    Count
};

using ItemID = int32_t;
using Gold = int64_t;

struct WeaponData
{
    ItemID ID;
    std::string Name;
    WeaponType Type;
    ItemGrade Grade;
    int32_t AttackPower;
    Gold Price;
};

void PrintWeaponData(const WeaponData &weapon);
void PrintWeaponsByType(const WeaponData weapons[], size_t count, WeaponType type);
const WeaponData *GetWeaponDataMaxAttackPower(const WeaponData *weapons, size_t count);
const WeaponData *GetWeaponDataMaxPrice(const WeaponData weapons[], size_t count);
const WeaponData *GetWeaponDataByID(const WeaponData weapons[], size_t count, ItemID id);
float GetWeaponAvgAttackPower(const WeaponData weapons[], size_t count);
std::string WeaponTypeToString(WeaponType type);
std::string ItemGradeToString(ItemGrade grade);