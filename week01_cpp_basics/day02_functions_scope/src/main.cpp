#include <iostream>
#include <cstdlib>
#include <vector>

#include "DamageCalculator.h"

void RunBattleSimulation(const AttackerStats &attacker, DefenderStats &defender)
{
	// battle simulation
	const bool isCritical = IsCriticalHit(attacker.CriticalChance);
	const int finalDamage = CalculateDamage(attacker, defender, isCritical);
	PrintBattleResult(attacker, defender, finalDamage, isCritical);

	// apply damage to defender
	defender.HP -= finalDamage;
	ClampHP(defender.HP);

	std::cout << "Defender remaining HP: " << defender.HP << std::endl;
}

int main()
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	AttackerStats attacker0;
	attacker0.AttackPower = 80;
	attacker0.CriticalChance = 0.5f;
	attacker0.CriticalMultiplier = 2.0f;

	AttackerStats attacker1;
	attacker1.AttackPower = 40;
	attacker1.CriticalChance = 0.3f;
	attacker1.CriticalMultiplier = 1.5f;

	AttackerStats attacker2;
	attacker2.AttackPower = 110;
	attacker2.CriticalChance = 0.46f;
	attacker2.CriticalMultiplier = 1.8f;

	std::vector<AttackerStats> attackers = {attacker0, attacker1, attacker2};

	DefenderStats defender;
	defender.HP = 300;
	defender.Defense = 10;

	std::cout << "Battle Start!" << std::endl;
	for (size_t i = 0; i < attackers.size(); ++i)
	{
		std::cout << "[" << (i + 1) << " Battle]" << std::endl;
		RunBattleSimulation(attackers[i], defender);
	}

	return 0;
}
