#include <iostream>
#include <string>

#include "character.h"

/*
    std::string name;
    int currentHP;
    int maxHP;
    int attackPower;
    */

void Character::TakeDamage(const int amount)
{
    if (amount <= 0)
    {
        std::cout << "Invalid damage amount: " << amount << std::endl;
        return;
    }
    mCurrentHP -= amount;

    ClampHP();
}

void Character::Heal(const int amount)
{
    if (amount <= 0)
    {
        std::cout << "Invalid heal amount: " << amount << std::endl;
        return;
    }
    mCurrentHP += amount;

    ClampHP();
}

const bool Character::IsDead() const
{
    return mCurrentHP <= 0;
}

void Character::PrintStatus() const
{
    std::cout << "------------------------" << std::endl;
    std::cout << "[" << mName << "]" << std::endl;
    std::cout << "HP: " << mCurrentHP << "/" << mMaxHP << std::endl;
    std::cout << "Attack Power: " << mAttackPower << std::endl;
    std::cout << "isDead: " << (IsDead() ? "Yes" : "No") << std::endl;
}

void Character::Revive(const int hp)
{
    if (IsDead())
    {
        mCurrentHP = hp > mMaxHP ? mMaxHP : hp;
    }
}

const bool Character::CanAttack() const
{
    return !IsDead();
}

void Character::SetAttackPower(const int attackPower)
{
    this->mAttackPower = attackPower < 0 ? 0 : attackPower;
}

void Character::ClampHP()
{
    if (mCurrentHP < 0)
    {
        mCurrentHP = 0;
    }
    else if (mCurrentHP > mMaxHP)
    {
        mCurrentHP = mMaxHP;
    }
}
