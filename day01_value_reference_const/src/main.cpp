#include <iostream>

struct PlayerStats
{
	int HP = 100;
	int Attack = 20;
	float MoveSpeed = 600.0f;
};

void printStats(const PlayerStats &stats)
{
	std::cout << "[printStats]\n";
	std::cout << "HP            : " << stats.HP << '\n';
	std::cout << "Attack        : " << stats.Attack << '\n';
	std::cout << "MoveSpeed     : " << stats.MoveSpeed << '\n';
}

void healByValue(PlayerStats stats, const int amount)
{
	stats.HP += amount;
	std::cout << "[healByReference] HP : " << stats.HP << '\n';
}

void healByReference(PlayerStats &stats, const int amount)
{
	stats.HP += amount;
	std::cout << "[healByReference] HP : " << stats.HP << '\n';
}

void takeDamage(PlayerStats &stats, const int amount)
{
	std::cout << "[takeDamage] before HP : " << stats.HP << '\n';
	std::cout << "[takeDamage] amount : " << amount << '\n';
	stats.HP = (amount < stats.HP) ? stats.HP - amount : 0;
}

bool isDead(const PlayerStats &stats)
{
	return stats.HP <= 0;
}

void main()
{
	PlayerStats playerStats;

	std::cout << "---- First Stats Values ----\n";
	printStats(playerStats);

	std::cout << "\n---- healByValue ----\n";
	healByValue(playerStats, 20);
	std::cout << "Origin Object playerStats HP : " << playerStats.HP << "\n\n";

	std::cout << "---- healByReference ----\n";
	healByReference(playerStats, 20);
	std::cout << "Origin Object playerStats HP : " << playerStats.HP << "\n\n";

	std::cout << "---- healByReference ----\n";
	takeDamage(playerStats, 200);
	std::cout << "Origin Object playerStats HP : " << playerStats.HP << "\n\n";

	std::cout << "---- isDead ----\n";
	std::cout << "Origin Object playerStats isDead? : " << isDead(playerStats) << '\n';
}