#include <iostream>
#include <string>

#include "character.h"

/*
    std::string name;
    int currentHP;
    int maxHP;
    int attackPower;
    */

void Character::takeDamage(const int amount)
{
    if (amount <= 0)
    {
        std::cout << "Invalid damage amount: " << amount << std::endl;
        return;
    }
    int newHP = currentHP - amount;
    currentHP = newHP < 0 ? 0 : newHP;
}

void Character::heal(const int amount)
{
    if (amount <= 0)
    {
        std::cout << "Invalid heal amount: " << amount << std::endl;
        return;
    }
    int newHP = currentHP + amount;
    currentHP = newHP > maxHP ? maxHP : newHP;
}

bool Character::isDead() const
{
    return currentHP <= 0;
}

void Character::printStatus() const
{
    std::cout << "------------------------" << std::endl;
    std::cout << "[" << name << "]" << std::endl;
    std::cout << "HP: " << currentHP << "/" << maxHP << std::endl;
    std::cout << "Attack Power: " << attackPower << std::endl;
    std::cout << "isDead: " << (isDead() ? "Yes" : "No") << std::endl;
}

void Character::revive(const int hp)
{
    if (isDead())
    {
        currentHP = hp > maxHP ? maxHP : hp;
    }
}

bool Character::canAttack() const
{
    return !isDead();
}

void Character::setAttackPower(const int attackPower)
{
    this->attackPower = attackPower < 0 ? 0 : attackPower;
}
