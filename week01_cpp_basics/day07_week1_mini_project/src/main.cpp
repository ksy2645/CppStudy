#include <string>
#include <iostream>

#include "Character.h"
#include "WeaponData.h"

int main()
{
    const size_t weaponCount = 5;
    WeaponData weapons[weaponCount] =
        {
            {1, "Excalibur", WeaponType::Sword, 70, ItemGrade::Epic, 100000},
            {2, "BastardSword", WeaponType::Sword, 20, ItemGrade::Common, 2000},
            {3, "CritalStaff", WeaponType::Staff, 60, ItemGrade::Epic, 110000},
            {4, "LongBow", WeaponType::Bow, 13, ItemGrade::Common, 1000},
            {5, "Balistar", WeaponType::Bow, 80, ItemGrade::Epic, 80000}};

    Character player("KIM", 200, 200, 40, nullptr);
    player.PrintStatus();
    std::cout << "-------------------------\n";

    PrintAllWeaponData(weapons, weaponCount);

    if (const WeaponData *findWeapon = FindWeaponByID(weapons, weaponCount, 3))
    {
        std::cout << "Find Weapon ItemID: 3\n";
        PrintWeaponData(*findWeapon);
        std::cout << "-------------------------\n";
        std::cout << "SetWeapon: " << findWeapon->Name << '\n';
        player.SetWeapon(findWeapon);
        player.PrintStatus();
    }
    else
    {
        std::cout << "Did not found Weapon ItemID: 3\n";
    }

    // std::cout << "-------------------------\n";
    // std::cout << "Player Final AttackPower: " << player.GetAttackPower() << '\n';

    std::cout << "-------------------------\n";
    if (const WeaponData *maxAttackPowerWeapon = FindMaxAttackPowerWeapon(weapons, weaponCount))
    {
        std::cout << "Find Strongest Weapon\n";
        PrintWeaponData(*maxAttackPowerWeapon);
    }

    std::cout << "-------------------------\n";
    if (const WeaponData *maxPriceWeapon = FindMaxPriceWeapon(weapons, weaponCount))
    {
        std::cout << "Find Most Expensive Weapon\n";
        PrintWeaponData(*maxPriceWeapon);
    }

    std::cout << "-------------------------\n";
    std::cout << "Print WeaponType::Sword\n";
    PrintWeaponDataByType(weapons, weaponCount, WeaponType::Sword);

    player.PrintAttackPowerStatistics();

    return 0;
}