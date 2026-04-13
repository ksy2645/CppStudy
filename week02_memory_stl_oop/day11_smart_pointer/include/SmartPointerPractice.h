#pragma once

#include <string>
#include <memory>

class Weapon
{
public:
    Weapon(const std::string &name, int attackPower);
    ~Weapon();
    void PrintStatus() const;

private:
    std::string mName;
    int mAttackPower;
};

class Monster
{
public:
    Monster(const std::string &name, std::unique_ptr<Weapon> weapon);
    void SetOwnedWeapon(std::unique_ptr<Weapon> weapon);
    void SetSharedWeapon(std::shared_ptr<Weapon> weapon);
    void PrintStatus() const;

private:
    std::string mName;
    std::unique_ptr<Weapon> mWeapon;
    std::shared_ptr<Weapon> mSharingWeapon;
};