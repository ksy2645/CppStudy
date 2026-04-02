#pragma once

#include <iostream>
#include <string>

class Character
{
public:
    Character(const std::string name, const int maxHP, const int attackPower)
        : mName(name), mCurrentHP(maxHP), mMaxHP(maxHP), mAttackPower(attackPower)
    {
        if (maxHP <= 0)
        {
            this->mMaxHP = 1;
            this->mCurrentHP = 1;
            std::cout << "Invalid maxHP: " << maxHP << ". Setting maxHP to 1." << std::endl;
        }

        if (mCurrentHP > mMaxHP)
        {
            this->mCurrentHP = mMaxHP;
            std::cout << "currentHP cannot exceed maxHP. Setting currentHP to maxHP: " << mMaxHP << std::endl;
        }

        if (mAttackPower < 0)
        {
            this->mAttackPower = 0;
            std::cout << "Invalid attackPower: " << mAttackPower << ". Setting attackPower to 0." << std::endl;
        }
    }

    void TakeDamage(const int amount);
    void Heal(const int amount);
    void Revive(const int hp);

    const bool IsDead() const;
    const bool CanAttack() const;
    void PrintStatus() const;

    void SetAttackPower(const int attackPower);

    const std::string &GetName() const { return mName; }
    const int GetAttackPower() const { return mAttackPower; }
    const int GetCurrentHP() const { return mCurrentHP; }
    const int GetMaxHP() const { return mMaxHP; }

private:
    std::string mName;
    int mCurrentHP;
    int mMaxHP;
    int mAttackPower;

    void ClampHP();
};