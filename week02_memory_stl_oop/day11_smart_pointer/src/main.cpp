#include <iostream>

#include "SmartPointerPractice.h"

void UniquePtrTest()
{
    std::cout << "###### UniquePtrTest ######\n";
    std::unique_ptr<Weapon> ironSword = std::make_unique<Weapon>("Iron Sword", 30);
    Monster goblin("Goblin", nullptr);

    goblin.PrintStatus();

    std::cout << "Goblin setted IronSword Weapon\n";
    goblin.SetOwnedWeapon(std::move(ironSword));
    goblin.PrintStatus();

    if (ironSword != nullptr)
    {
        ironSword.get()->PrintStatus();
    }
    else
    {
        std::cout << "Iron Sword has been moved\n";
    }
}

void SharedPtrTest()
{
    std::cout << "###### SharedPtrTest ######\n";
    std::shared_ptr<Weapon> sharingWeapon = std::make_shared<Weapon>("Sharing Weapon", 10);
    Monster orc1("Orc_1", nullptr);
    Monster orc2("Orc_2", nullptr);
    Monster orc3("Orc_3", nullptr);

    orc1.SetSharedWeapon(sharingWeapon);
    orc1.PrintStatus();
    orc2.SetSharedWeapon(sharingWeapon);
    orc2.PrintStatus();
    orc3.SetSharedWeapon(sharingWeapon);
    orc3.PrintStatus();
}

void WeakPtrTest()
{
    std::cout << "###### WeakPtrTest ######\n";
    std::shared_ptr<Weapon> sharingWeaponForWeakPtr = std::make_shared<Weapon>("Sharing Weapon for weak_ptr", 10);
    std::weak_ptr<Weapon> weakPtrWeapon = sharingWeaponForWeakPtr;
    std::cout << "Sharing Weapon for weak_ptr use count: " << sharingWeaponForWeakPtr.use_count() << '\n';

    if (std::shared_ptr<Weapon> locked = weakPtrWeapon.lock())
    {
        std::cout << "weak_ptr lock success\n";
        locked->PrintStatus();
        std::cout << "Sharing Weapon for weak_ptr use count: " << sharingWeaponForWeakPtr.use_count() << '\n';
    }
    else
    {
        std::cout << "weak_ptr lock fail\n";
    }

    sharingWeaponForWeakPtr.reset();

    if (std::shared_ptr<Weapon> locked = weakPtrWeapon.lock())
    {
        std::cout << "weak_ptr lock success\n";
        locked->PrintStatus();
        std::cout << "Sharing Weapon for weak_ptr use count: " << sharingWeaponForWeakPtr.use_count() << '\n';
    }
    else
    {
        std::cout << "weak_ptr lock fail\n";
    }

    std::cout << "Sharing Weapon for weak_ptr use count: " << sharingWeaponForWeakPtr.use_count() << '\n';
}

int main()
{
    UniquePtrTest();
    std::cout << '\n';
    SharedPtrTest();
    std::cout << '\n';
    WeakPtrTest();

    return 0;
}