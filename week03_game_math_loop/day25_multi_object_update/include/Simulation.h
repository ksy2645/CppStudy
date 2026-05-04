#pragma once
#include <vector>
#include "Character.h"

struct DamageEvent
{
    DamageEvent(size_t targetIdx, int32_t damage)
        : TargetIdx(targetIdx), Damage(damage)
    {
    }
    size_t TargetIdx;
    int32_t Damage;
};

class Simulation
{
public:
    void AddCharacter(const Character &character);
    void Update(float deltaTime);
    void PrintAll() const;

private:
    void RemoveDeadCharacters();
    Character *GetClosestEnemy(const Character &fromCharacter);

private:
    std::vector<Character> mCharacters;
};