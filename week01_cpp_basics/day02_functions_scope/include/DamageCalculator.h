struct AttackerStats
{
    int attackPower;
    float criticalChance;
    float criticalMultiplier;
};

struct DefenderStats
{
    int HP;
    int Defense;
};

bool isCriticalHit(const float criticalChance);
int applyDefense(const int rawDamage, const int defense);
int calculateDamage(const AttackerStats &attacker, const DefenderStats &defender, const bool isCritical);
void printBattleResult(const AttackerStats &attacker, const DefenderStats &defender, const int finalDamage, const bool isCritical);

void clampHP(int &hp);