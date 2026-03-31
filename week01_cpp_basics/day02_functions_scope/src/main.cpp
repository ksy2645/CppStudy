#include <iostream>
#include <cstdlib>
#include <vector>

#include "DamageCalculator.h"

void runBattleSimulation(const AttackerStats &attacker, DefenderStats &defender)
{
	// battle simulation
	const bool isCritical = isCriticalHit(attacker.criticalChance);
	const int finalDamage = calculateDamage(attacker, defender, isCritical);
	printBattleResult(attacker, defender, finalDamage, isCritical);

	// apply damage to defender
	defender.HP -= finalDamage;
	clampHP(defender.HP);

	std::cout << "Defender remaining HP: " << defender.HP << std::endl;
}

int main()
{
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	AttackerStats attacker0;
	attacker0.attackPower = 80;
	attacker0.criticalChance = 0.5f;
	attacker0.criticalMultiplier = 2.0f;

	AttackerStats attacker1;
	attacker1.attackPower = 40;
	attacker1.criticalChance = 0.3f;
	attacker1.criticalMultiplier = 1.5f;

	AttackerStats attacker2;
	attacker2.attackPower = 110;
	attacker2.criticalChance = 0.46f;
	attacker2.criticalMultiplier = 1.8f;

	std::vector<AttackerStats> attackers = {attacker0, attacker1, attacker2};

	DefenderStats defender;
	defender.HP = 300;
	defender.Defense = 10;

	std::cout << "Battle Start!" << std::endl;
	for (size_t i = 0; i < attackers.size(); ++i)
	{
		std::cout << "[" << (i + 1) << " Battle]" << std::endl;
		runBattleSimulation(attackers[i], defender);
	}

	return 0;
}
