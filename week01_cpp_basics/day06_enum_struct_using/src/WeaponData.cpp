#include <iostream>
#include <limits>

#include "WeaponData.h"

// enum class WeaponType : uint8_t
// {
//     Sword,
//     Bow,
//     Staff,
// };

// using ItemID = int32_t;

// struct WeaponData
// {
//     ItemID ID;
//     std::string Name;
//     WeaponType Type;
//     int32_t AttackPower;
//     int64_t Price;
// };

void PrintWeaponData(const WeaponData &weapon)
{
    std::cout << "IDL " << weapon.ID << '\n';
    std::cout << "Name: " << weapon.Name << '\n';
    std::cout << "Type: " << WeaponTypeToString(weapon.Type) << '\n';
    std::cout << "Grade: " << ItemGradeToString(weapon.Grade) << '\n';
    std::cout << "Attack Power: " << weapon.AttackPower << '\n';
    std::cout << "Price: " << weapon.Price << '\n';
}

void PrintWeaponsByType(const WeaponData weapons[], size_t count, WeaponType type)
{
    std::cout << "Weapons of type: " << WeaponTypeToString(type) << '\n';
    for (size_t ii = 0; ii < count; ++ii)
    {
        if (weapons[ii].Type == type)
        {
            PrintWeaponData(weapons[ii]);
            // std::cout << "-------------------" << std::endl;
        }
    }
}

const WeaponData *GetWeaponDataMaxAttackPower(const WeaponData *weapons, size_t count)
{
    if (weapons == nullptr || count == 0)
    {
        return nullptr;
    }

    const WeaponData *maxWeapon = nullptr;
    int32_t maxAttackPower = std::numeric_limits<int32_t>::min();
    ;
    for (size_t ii = 0; ii < count; ++ii)
    {
        if (maxAttackPower < weapons[ii].AttackPower)
        {
            maxAttackPower = weapons[ii].AttackPower;
            maxWeapon = &weapons[ii];
        }
    }

    return maxWeapon;
}

const WeaponData *GetWeaponDataMaxPrice(const WeaponData weapons[], size_t count)
{
    if (weapons == nullptr || count == 0)
    {
        return nullptr;
    }

    const WeaponData *maxWeapon = nullptr;
    int64_t maxPrice = std::numeric_limits<int64_t>::min();
    for (size_t ii = 0; ii < count; ++ii)
    {
        if (maxPrice < weapons[ii].Price)
        {
            maxPrice = weapons[ii].Price;
            maxWeapon = &weapons[ii];
        }
    }

    return maxWeapon;
}

const WeaponData *GetWeaponDataByID(const WeaponData weapons[], size_t count, ItemID id)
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

float GetWeaponAvgAttackPower(const WeaponData weapons[], size_t count)
{
    if (weapons == nullptr || count == 0)
    {
        return 0;
    }

    int64_t totalAttackPower = 0;
    for (size_t ii = 0; ii < count; ++ii)
    {
        totalAttackPower += weapons[ii].AttackPower;
    }

    return static_cast<float>(totalAttackPower) / static_cast<float>(count);
}

std::string WeaponTypeToString(WeaponType type)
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

std::string ItemGradeToString(ItemGrade grade)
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
        return "Unknown";
    }
}
