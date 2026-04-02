#include <iostream>

struct PlayerStats
{
	int HP = 100;
	int Attack = 20;
	float MoveSpeed = 600.0f;
};

void PrintStats(const PlayerStats &stats)
{
	std::cout << "[printStats]\n";
	std::cout << "HP            : " << stats.HP << '\n';
	std::cout << "Attack        : " << stats.Attack << '\n';
	std::cout << "MoveSpeed     : " << stats.MoveSpeed << '\n';
}

void HealByValue(PlayerStats stats, const int amount)
{
	stats.HP += amount;
	std::cout << "[healByReference] HP : " << stats.HP << '\n';
}

void HealByReference(PlayerStats &stats, const int amount)
{
	stats.HP += amount;
	std::cout << "[healByReference] HP : " << stats.HP << '\n';
}

void TakeDamage(PlayerStats &stats, const int amount)
{
	std::cout << "[takeDamage] before HP : " << stats.HP << '\n';
	std::cout << "[takeDamage] amount : " << amount << '\n';
	stats.HP = (amount < stats.HP) ? stats.HP - amount : 0;
}

bool IsDead(const PlayerStats &stats)
{
	return stats.HP <= 0;
}

void main()
{
	PlayerStats playerStats;

	std::cout << "---- First Stats Values ----\n";
	PrintStats(playerStats);

	std::cout << "\n---- healByValue ----\n";
	HealByValue(playerStats, 20);
	std::cout << "Origin Object playerStats HP : " << playerStats.HP << "\n\n";

	std::cout << "---- healByReference ----\n";
	HealByReference(playerStats, 20);
	std::cout << "Origin Object playerStats HP : " << playerStats.HP << "\n\n";

	std::cout << "---- healByReference ----\n";
	TakeDamage(playerStats, 200);
	std::cout << "Origin Object playerStats HP : " << playerStats.HP << "\n\n";

	std::cout << "---- isDead ----\n";
	std::cout << "Origin Object playerStats isDead? : " << IsDead(playerStats) << '\n';
}