struct AttackerStats
{
    int AttackPower;
    float CriticalChance;
    float CriticalMultiplier;
};

struct DefenderStats
{
    int HP;
    int Defense;
};

bool IsCriticalHit(const float criticalChance);
int ApplyDefense(const int rawDamage, const int defense);
int CalculateDamage(const AttackerStats &attacker, const DefenderStats &defender, const bool isCritical);
void PrintBattleResult(const AttackerStats &attacker, const DefenderStats &defender, const int finalDamage, const bool isCritical);

void ClampHP(int &hp);