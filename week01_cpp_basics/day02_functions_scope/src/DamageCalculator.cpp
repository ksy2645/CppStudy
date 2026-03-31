#include <cstdlib>
#include <iostream>

#include "DamageCalculator.h"

bool isCriticalHit(const float criticalChance)
{
    const int randomValue = std::rand() % 100;
    const int chancePercent = static_cast<int>(criticalChance * 100.f);

    return randomValue < chancePercent;
}

int applyDefense(const int rawDamage, const int defense)
{
    const int finalDamage = rawDamage < defense ? 0 : rawDamage - defense;
    return finalDamage;
}

int calculateDamage(const AttackerStats &attacker, const DefenderStats &defender, const bool isCritical)
{
    int rawDamage = attacker.attackPower;
    if (isCritical)
    {
        rawDamage *= attacker.criticalMultiplier;
    }

    return applyDefense(rawDamage, defender.Defense);
}

void printBattleResult(const AttackerStats &attacker, const DefenderStats &defender, const int finalDamage, const bool isCritical)
{
    std::cout << "Attacker attack power: " << attacker.attackPower << std::endl;
    std::cout << "Attacker critical chance: " << attacker.criticalChance << std::endl;
    std::cout << "Attacker critical multiplier: " << attacker.criticalMultiplier << std::endl;
    std::cout << "Defender HP: " << defender.HP << std::endl;
    std::cout << "Defender Defense: " << defender.Defense << std::endl;
    std::cout << "Is critical hit: " << (isCritical ? "Yes" : "No") << std::endl;
    std::cout << "Final damage: " << finalDamage << std::endl;
}

void clampHP(int &hp)
{
    if (hp < 0)
    {
        hp = 0;
    }
}
