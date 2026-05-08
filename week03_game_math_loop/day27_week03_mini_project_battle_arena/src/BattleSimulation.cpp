#include "BattleSimulation.h"
#include <iostream>

void BattleSimulation::AddCharacter(const Character &character)
{
    mCharacters.push_back(character);
}

void BattleSimulation::Update(float deltaTime)
{
    if (mCharacters.empty())
    {
        return;
    }

    if (deltaTime < 0.f)
    {
        deltaTime = 0.f;
    }

    UpdateCoolDown(deltaTime);
    UpdateTarget();
    UpdateMovement(deltaTime);
    std::vector<DamageEvent> damageEvents;
    UpdateAttackJudge(damageEvents);
    UpdateDamageApply(damageEvents);
    RemoveDeadCharacters();
}

void BattleSimulation::PrintAll() const
{
    if (mCharacters.empty())
    {
        return;
    }

    const size_t size = mCharacters.size();
    for (size_t ii = 0; ii < size; ++ii)
    {
        mCharacters[ii].PrintStatus();
        std::cout << '\n';
    }
}

void BattleSimulation::PrintLogs() const
{
    mLogs.PrintAll();
}

bool BattleSimulation::IsBattleFinished() const
{
    if (mCharacters.empty())
    {
        return true;
    }

    const ETeam tempTeam = mCharacters[0].GetTeam();
    for (const Character &character : mCharacters)
    {
        if (tempTeam != character.GetTeam())
        {
            return false;
        }
    }

    return true;
}

void BattleSimulation::UpdateCoolDown(float deltaTime)
{
    for (Character &character : mCharacters)
    {
        if (character.IsDead())
        {
            continue;
        }

        character.UpdateCoolTime(deltaTime);
    }
}

void BattleSimulation::UpdateTarget()
{
    for (Character &character : mCharacters)
    {
        if (character.IsDead())
        {
            continue;
        }

        character.SetTarget(FindNearestEnemy(character));
    }
}

void BattleSimulation::UpdateMovement(float deltaTime)
{
    for (Character &character : mCharacters)
    {
        if (character.IsDead())
        {
            continue;
        }

        character.MoveFoward(deltaTime);
    }
}

void BattleSimulation::UpdateAttackJudge(std::vector<DamageEvent> &outDamageEvents)
{
    const size_t count = mCharacters.size();
    for (size_t ii = 0; ii < count; ++ii)
    {
        Character &attacker = mCharacters[ii];
        if (attacker.IsDead())
        {
            continue;
        }

        if (false == attacker.CanAttack())
        {
            continue;
        }

        const Character *target = attacker.GetTarget();
        if (nullptr == target)
        {
            continue;
        }

        if (false == attacker.IsInAttackRange(*target))
        {
            continue;
        }

        for (size_t jj = 0; jj < count; ++jj)
        {
            const Character &attackee = mCharacters[jj];
            if (&attackee == target)
            {
                outDamageEvents.push_back(DamageEvent(ii, jj, attacker.GetAttackPower(), attackee.GetDamageType()));
                attacker.StartAttackCoolTime();
                mLogs.Add("[" + attacker.GetName() + "] attacks [" + attackee.GetName() + "] for " + std::to_string(attacker.GetAttackPower()) + " damage.");
                break;
            }
        }
    }
}

void BattleSimulation::UpdateDamageApply(const std::vector<DamageEvent> &damageEvents)
{
    for (const DamageEvent damageEvent : damageEvents)
    {
        const Character &attacker = mCharacters[damageEvent.AttackIdx];
        Character &attackee = mCharacters[damageEvent.TargetIdx];
        attackee.TakeDamage(damageEvent.Damage);

        if (attackee.IsDead())
        {
            mLogs.Add("[" + attackee.GetName() + "] is Dead.");
        }
    }
}

void BattleSimulation::RemoveDeadCharacters()
{
    if (mCharacters.empty())
    {
        return;
    }

    std::vector<Character>::iterator iter = mCharacters.begin();
    while (iter != mCharacters.end())
    {
        if (iter->IsDead())
        {
            iter = mCharacters.erase(iter);
        }
        else
        {
            ++iter;
        }
    }
}

const Character *BattleSimulation::FindNearestEnemy(const Character &character) const
{
    float minDistance = 0.f;
    const Character *rv = nullptr;
    for (const Character &target : mCharacters)
    {
        if (&character == &target)
        {
            continue;
        }

        if (target.IsDead())
        {
            continue;
        }

        if (character.GetTeam() == target.GetTeam())
        {
            continue;
        }

        float distance = Vector2::Distance(character.GetPosition(), target.GetPosition());
        if (nullptr == rv || distance < minDistance)
        {
            minDistance = distance;
            rv = &target;
        }
    }

    return rv;
}
