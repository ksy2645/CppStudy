#include "Simulation.h"

#include <iostream>

void Simulation::AddCharacter(const Character &character)
{
    mCharacters.push_back(character);
}

void Simulation::Update(float deltaTime)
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

    // update cooldown phase
    const size_t size = mCharacters.size();
    for (size_t ii = 0; ii < size; ++ii)
    {
        Character &Character = mCharacters[ii];
        if (Character.IsDead())
        {
            continue;
        }

        Character.UpdateCooldown(deltaTime);
    }

    // move phase
    for (size_t ii = 1; ii < size; ++ii)
    {
        Character &monster = mCharacters[ii];
        if (monster.IsDead())
        {
            continue;
        }

        const Character *target = GetClosestEnemy(monster);
        if (nullptr == target)
        {
            break;
        }

        monster.MoveToward(target->GetPos(), deltaTime);
    }

    // attack phase
    std::vector<DamageEvent> damageEvents;
    for (size_t ii = 0; ii < size; ++ii)
    {
        Character &attacker = mCharacters[ii];
        if (attacker.IsDead())
        {
            continue;
        }

        Character *target = GetClosestEnemy(attacker);
        if (nullptr == target)
        {
            break;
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

            if (attacker.TryAttack(attackee))
            {
                damageEvents.push_back(DamageEvent(jj, attacker.GetAttackPower()));
                break;
            }
        }
    }

    for (const DamageEvent &damageEvent : damageEvents)
    {
        mCharacters[damageEvent.TargetIdx].TakeDamage(damageEvent.Damage);
    }

    // fin
    RemoveDeadCharacters();
}

void Simulation::PrintAll() const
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

Character *Simulation::GetClosestEnemy(const Character &character)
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

void Simulation::RemoveDeadCharacters()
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
