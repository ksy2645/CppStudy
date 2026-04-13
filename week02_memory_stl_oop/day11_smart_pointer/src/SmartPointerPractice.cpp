#include <iostream>

#include "SmartPointerPractice.h"

Weapon::Weapon(const std::string &name, int attackPower)
    : mName(name), mAttackPower(attackPower)
{
    if (mAttackPower <= 0)
    {
        mAttackPower = 1;
    }
}

Weapon::~Weapon()
{
    std::cout << "Weapon [" << mName << "] Destroyed\n";
}

void Weapon::PrintStatus() const
{
    std::cout << "Weapon Name: " << mName << '\n';
    std::cout << "Weapon Attack Power: " << mAttackPower << '\n';
}

Monster::Monster(const std::string &name, std::unique_ptr<Weapon> weapon)
    : mName(name), mWeapon(std::move(weapon))
{
    // mWeapon = std::move(weapon);
}

void Monster::SetOwnedWeapon(std::unique_ptr<Weapon> weapon)
{
    mWeapon = std::move(weapon);
}

void Monster::SetSharedWeapon(std::shared_ptr<Weapon> weapon)
{
    mSharingWeapon = weapon;
}

void Monster::PrintStatus() const
{
    std::cout << "--------------\n";
    std::cout << "Monster Name: " << mName << '\n';

    std::cout << "[Weapon]\n";
    if (mWeapon != nullptr)
    {
        mWeapon->PrintStatus();
    }
    else
    {
        std::cout << "Monster have no weapon.\n";
    }

    std::cout << "[Sharing Weapon]\n";
    if (mSharingWeapon != nullptr)
    {
        mSharingWeapon->PrintStatus();
        std::cout << "Sharing Weapon use count: " << mSharingWeapon.use_count() << '\n';
    }
    else
    {
        std::cout << "Monster have no sharing weapon.\n";
    }
}