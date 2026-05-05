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

    Character &player = mCharacters[0];
    if (player.IsDead())
    {
        return;
    }

    // mLogs.Clear();

    std::vector<DamageEvent> damageEvents;
    // update cooldown phase
    UpdateCooldowns(deltaTime);
    // target select phase
    UpdateTarget();
    // move phase
    MoveCharacters(deltaTime);
    // attack judge phase
    CollectAttackEvents(damageEvents);
    // damage apply phase
    ApplyDamageEvents(damageEvents);
    // dead object process phase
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

void BattleSimulation::PrintLogs() const
{
    mLogs.PrintAll();
}

void BattleSimulation::UpdateCooldowns(float deltaTime)
{
    const size_t size = mCharacters.size();
    for (size_t ii = 0; ii < size; ++ii)
    {
        Character &character = mCharacters[ii];
        if (character.IsDead())
        {
            continue;
        }

        character.UpdateCooldown(deltaTime);
    }
}

void BattleSimulation::UpdateTarget()
{
    const size_t size = mCharacters.size();
    for (size_t ii = 0; ii < size; ++ii)
    {
        Character &character = mCharacters[ii];
        if (character.IsDead())
        {
            continue;
        }

        const Character *target = GetClosestEnemy(character);
        if (nullptr == target)
        {
            character.SetTarget(nullptr);
            continue;
        }

        character.SetTarget(target);
    }
}

void BattleSimulation::MoveCharacters(float deltaTime)
{
    // without player
    const size_t size = mCharacters.size();
    for (size_t ii = 1; ii < size; ++ii)
    {
        Character &monster = mCharacters[ii];
        if (monster.IsDead())
        {
            continue;
        }

        const Character *target = monster.GetTarget();
        if (nullptr == target)
        {
            continue;
        }

        monster.MoveToward(target->GetPos(), deltaTime);
    }
}

void BattleSimulation::CollectAttackEvents(std::vector<DamageEvent> &outDamageEvents)
{
    const size_t size = mCharacters.size();
    for (size_t ii = 0; ii < size; ++ii)
    {
        Character &attacker = mCharacters[ii];
        if (attacker.IsDead())
        {
            continue;
        }

        const Character *target = attacker.GetTarget();
        if (nullptr == target)
        {
            continue;
        }

        for (size_t jj = 0; jj < size; ++jj)
        {
            if (ii == jj)
            {
                continue;
            }

            Character &attackee = mCharacters[jj];
            if (&attackee != target)
            {
                continue;
            }

            if (attacker.CanAttack(attackee))
            {
                outDamageEvents.push_back(DamageEvent(ii, jj, attacker.GetAttackPower(), attacker.GetDamageType()));
                attacker.StartAttackCoolTime();

                mLogs.AddLog("[" + attacker.GetName() + "] attacks [" + attackee.GetName() + "] for " + std::to_string(attacker.GetAttackPower()) + " damage.");
                break;
            }
        }
    }
}

void BattleSimulation::ApplyDamageEvents(const std::vector<DamageEvent> &damageEvents)
{
    for (const DamageEvent &damageEvent : damageEvents)
    {
        mCharacters[damageEvent.TargetIdx].TakeDamage(damageEvent.Damage, damageEvent.DamageType);
    }
}

Character *BattleSimulation::GetClosestEnemy(const Character &character)
{
    if (mCharacters.empty())
    {
        return nullptr;
    }

    Character *closestEnemy = nullptr;
    float minDistance = 0.f;
    for (Character &target : mCharacters)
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

        float distance = Vector2::Distance(character.GetPos(), target.GetPos());
        if (nullptr == closestEnemy || distance < minDistance)
        {
            minDistance = distance;
            closestEnemy = &target;
        }
    }

    return closestEnemy;
}

void BattleSimulation::RemoveDeadCharacters()
{
    if (mCharacters.empty())
    {
        return;
    }

    // without player
    std::vector<Character>::iterator iter = mCharacters.end();
    while (iter != mCharacters.begin())
    {
        --iter;
        if (iter->IsDead())
        {
            std::cout << iter->GetName() << " is deleted.\n";
            mCharacters.erase(iter);
        }
    }
}
