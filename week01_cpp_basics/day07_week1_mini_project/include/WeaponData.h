#pragma once

#include <string>
#include <stddef.h>
#include <stdint.h>

using ItemID = uint32_t;
using Gold = uint64_t;

enum class WeaponType : uint8_t
{
    Sword,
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

struct WeaponData
{
    ItemID ID;
    std::string Name;
    WeaponType Type;
    uint32_t AttackPower;
    ItemGrade Grade;
    Gold Price;
};

void PrintWeaponData(const WeaponData &weapon);
void PrintAllWeaponData(const WeaponData weapons[], size_t count);
void PrintWeaponDataByType(const WeaponData weapons[], size_t count, const WeaponType type);
const WeaponData *FindWeaponByID(const WeaponData weapons[], size_t count, ItemID id);
const WeaponData *FindMaxAttackPowerWeapon(const WeaponData weapons[], size_t count);
const WeaponData *FindMaxPriceWeapon(const WeaponData weapons[], size_t count);
std::string GetWeaponTypeString(WeaponType type);
std::string GetItemGradeString(ItemGrade grade);
