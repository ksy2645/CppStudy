#include <iostream>
#include <string>
#include <stddef.h>
#include <stdint.h>

#include "WeaponData.h"

// struct WeaponData
// {
//     ItemID ID;
//     std::string Name;
//     WeaponType Type;
//     uint32_t AttackPower;
//     Gold Price;
// };

void PrintWeaponData(const WeaponData &weapon)
{
    std::cout << "ID: " << weapon.ID << '\n';
    std::cout << "Name: " << weapon.Name << '\n';
    std::cout << "Type: " << GetWeaponTypeString(weapon.Type) << '\n';
    std::cout << "Attack Power: " << weapon.AttackPower << '\n';
    std::cout << "ItemGrade: " << GetItemGradeString(weapon.Grade) << '\n';
    std::cout << "Price: " << weapon.Price << " Gold" << '\n';
}

void PrintAllWeaponData(const WeaponData weapons[], size_t count)
{
    if (weapons == nullptr || count == 0)
    {
        return;
    }

    for (size_t ii = 0; ii < count; ++ii)
    {
        std::cout << "Weapon " << ii + 1 << ":\n";
        PrintWeaponData(weapons[ii]);
        std::cout << "-------------------------\n";
    }
}

void PrintWeaponDataByType(const WeaponData weapons[], size_t count, const WeaponType type)
{
    if (weapons == nullptr || count == 0)
    {
        return;
    }

    for (size_t ii = 0; ii < count; ++ii)
    {
        if (weapons[ii].Type != type)
        {
            continue;
        }
        PrintWeaponData(weapons[ii]);
        std::cout << "-------------------------\n";
    }
}

const WeaponData *FindWeaponByID(const WeaponData weapons[], size_t count, ItemID id)
{
    if (weapons == nullptr || count == 0)
    {
        return nullptr;
    }

    for (size_t ii = 0; ii < count; ++ii)
    {
        if (weapons[ii].ID == id)
        {
            return &weapons[ii];
        }
    }
    return nullptr;
}
const WeaponData *FindMaxAttackPowerWeapon(const WeaponData weapons[], size_t count)
{
    if (weapons == nullptr || count == 0)
    {
        return nullptr;
    }

    const WeaponData *maxAttackPowerWeapon = &weapons[0];
    for (size_t ii = 1; ii < count; ++ii)
    {
        if (maxAttackPowerWeapon->AttackPower < weapons[ii].AttackPower)
        {
            maxAttackPowerWeapon = &weapons[ii];
        }
    }
    return maxAttackPowerWeapon;
}

const WeaponData *FindMaxPriceWeapon(const WeaponData weapons[], size_t count)
{
    if (weapons == nullptr || count == 0)
    {
        return nullptr;
    }
    const WeaponData *maxPriceWeapon = &weapons[0];
    for (size_t ii = 1; ii < count; ++ii)
    {
        if (maxPriceWeapon->Price < weapons[ii].Price)
        {
            maxPriceWeapon = &weapons[ii];
        }
    }

    return maxPriceWeapon;
}

const std::string GetWeaponTypeString(WeaponType type)
{
    switch (type)
    {
    case WeaponType::Sword:
        return "Sword";
    case WeaponType::Bow:
        return "Bow";
    case WeaponType::Staff:
        return "Staff";
    default:
        return "Unknown";
    }
}

const std::string GetItemGradeString(ItemGrade grade)
{
    switch (grade)
    {
    case ItemGrade::Common:
        return "Common";
    case ItemGrade::Rare:
        return "Rare";
    case ItemGrade::Epic:
        return "Epic";
    default:
        return "None";
    }
}