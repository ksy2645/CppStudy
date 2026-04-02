#include <cstdlib>
#include <iostream>

#include "DamageCalculator.h"

bool IsCriticalHit(const float criticalChance)
{
    const int randomValue = std::rand() % 100;
    const int chancePercent = static_cast<int>(criticalChance * 100.f);

    return randomValue < chancePercent;
}

int ApplyDefense(const int rawDamage, const int defense)
{
    const int finalDamage = rawDamage < defense ? 0 : rawDamage - defense;
    return finalDamage;
}

int CalculateDamage(const AttackerStats &attacker, const DefenderStats &defender, const bool isCritical)
{
    int rawDamage = attacker.AttackPower;
    if (isCritical)
    {
        rawDamage *= attacker.CriticalMultiplier;
    }

    return ApplyDefense(rawDamage, defender.Defense);
}

void PrintBattleResult(const AttackerStats &attacker, const DefenderStats &defender, const int finalDamage, const bool isCritical)
{
    std::cout << "Attacker attack power: " << attacker.AttackPower << std::endl;
    std::cout << "Attacker critical chance: " << attacker.CriticalChance << std::endl;
    std::cout << "Attacker critical multiplier: " << attacker.CriticalMultiplier << std::endl;
    std::cout << "Defender HP: " << defender.HP << std::endl;
    std::cout << "Defender Defense: " << defender.Defense << std::endl;
    std::cout << "Is critical hit: " << (isCritical ? "Yes" : "No") << std::endl;
    std::cout << "Final damage: " << finalDamage << std::endl;
}

void ClampHP(int &hp)
{
    if (hp < 0)
    {
        hp = 0;
    }
}
