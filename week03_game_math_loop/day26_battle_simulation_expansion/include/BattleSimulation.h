#pragma once
#include <vector>
#include "Character.h"
#include "BattleLog.h"

struct DamageEvent
{
    DamageEvent(size_t attackerIdx, size_t targetIdx, int32_t damage, EDamageType damageType)
        : AttackerIdx(attackerIdx), TargetIdx(targetIdx), Damage(damage), DamageType(damageType)
    {
    }
    size_t AttackerIdx;
    size_t TargetIdx;
    int32_t Damage;
    EDamageType DamageType;
};

class BattleSimulation
{
public:
    void AddCharacter(const Character &character);
    void Update(float deltaTime);
    void PrintAll() const;
    bool IsBattleFinished() const;
    void PrintLogs() const;

private:
    void UpdateCooldowns(float deltaTime);
    void UpdateTarget();
    void MoveCharacters(float deltaTime);
    void CollectAttackEvents(std::vector<DamageEvent> &outDamageEvents);
    void ApplyDamageEvents(const std::vector<DamageEvent> &damageEvents);
    void RemoveDeadCharacters();

    Character *GetClosestEnemy(const Character &fromCharacter);

private:
    std::vector<Character> mCharacters;
    BattleLog mLogs;
};