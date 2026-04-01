#pragma once

#include <string>

class Character
{
public:
    Character(const std::string name, const int maxHP, const int attackPower)
        : name(name), currentHP(maxHP), maxHP(maxHP), attackPower(attackPower)
    {
        if (maxHP <= 0)
        {
            this->maxHP = 1;
            this->currentHP = 1;
            std::cout << "Invalid maxHP: " << maxHP << ". Setting maxHP to 1." << std::endl;
        }

        if (currentHP > maxHP)
        {
            this->currentHP = maxHP;
            std::cout << "currentHP cannot exceed maxHP. Setting currentHP to maxHP: " << maxHP << std::endl;
        }

        if (attackPower < 0)
        {
            this->attackPower = 0;
            std::cout << "Invalid attackPower: " << attackPower << ". Setting attackPower to 0." << std::endl;
        }
    }

    void takeDamage(const int amount);
    void heal(const int amount);
    void revive(const int hp);

    bool isDead() const;
    bool canAttack() const;
    void printStatus() const;

    void setAttackPower(const int attackPower);

    const std::string &getName() const { return name; }
    const int getAttackPower() const { return attackPower; }
    const int getCurrentHP() const { return currentHP; }
    const int getMaxHP() const { return maxHP; }

private:
    std::string name;
    int currentHP;
    int maxHP;
    int attackPower;
};