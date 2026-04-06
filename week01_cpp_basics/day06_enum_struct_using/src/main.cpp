#include <iostream>

#include "WeaponData.h"

int main()
{
    const size_t weaponCount = 3;
    WeaponData weapons[weaponCount] = {
        {1, "Excalibur", WeaponType::Sword, ItemGrade::Epic, 100, 1000},
        {2, "Longbow", WeaponType::Bow, ItemGrade::Rare, 80, 800},
        {3, "Wizard Staff", WeaponType::Staff, ItemGrade::Epic, 120, 1200}};

    for (const WeaponData &weapon : weapons)
    {
        PrintWeaponData(weapon);
        std::cout << "-------------------\n";
    }

    PrintWeaponsByType(weapons, weaponCount, WeaponType::Sword);

    std::cout << "-------------------\n";
    const WeaponData *maxWeapon = GetWeaponDataMaxAttackPower(weapons, weaponCount);
    if (maxWeapon)
    {
        std::cout << "Weapon with highest attack power:\n";
        PrintWeaponData(*maxWeapon);
        std::cout << "-------------------\n";
    }

    const WeaponData *weaponByID = GetWeaponDataByID(weapons, weaponCount, 2);
    if (weaponByID)
    {
        std::cout << "Weapon with ID 2:\n";
        PrintWeaponData(*weaponByID);
        std::cout << "-------------------\n";
    }

    std::cout << "Average attack power: " << GetWeaponAvgAttackPower(weapons, weaponCount) << '\n';

    return 0;
}