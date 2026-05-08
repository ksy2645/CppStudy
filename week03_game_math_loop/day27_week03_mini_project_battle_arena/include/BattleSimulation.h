#pragma once
#include <cstdint>
#include <vector>

#include "Character.h"
#include "BattleLog.h"

struct DamageEvent
{
    size_t AttackIdx;
    size_t TargetIdx;
    int32_t Damage;
    EDamageType DamageType;

    DamageEvent(size_t attackIdx,
                size_t targetIdx,
                int32_t damage,
                EDamageType damageType)
        : AttackIdx(attackIdx),
          TargetIdx(targetIdx),
          Damage(damage),
          DamageType(damageType)
    {
    }
};

class BattleSimulation
{
public:
    void AddCharacter(const Character &character);
    void Update(float deltaTime);
    void PrintAll() const;
    void PrintLogs() const;

    bool IsBattleFinished() const;

private:
    void UpdateCoolDown(float deltaTime);
    void UpdateTarget();
    void UpdateMovement(float deltaTime);
    void UpdateAttackJudge(std::vector<DamageEvent> &outDamageEvents);
    void UpdateDamageApply(const std::vector<DamageEvent> &damageEvents);
    void RemoveDeadCharacters();
    const Character *FindNearestEnemy(const Character &character) const;

private:
    std::vector<Character> mCharacters;
    BattleLog mLogs;
};