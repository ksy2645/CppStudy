#include "MonsterCooldown.h"
#include <iostream>

Monster::Monster(const std::string &name, uint32_t hp)
    : mName(name),
      mHP(hp),
      mState(EMonsterState::Idle),
      mSightRange(5.f),
      mAttackRange(2.f),
      mAttackCooltime(2.f),
      mAttackCooltimeRemain(0.f)
{
}

void Monster::Update(float deltaTime, float distanceToPlayer)
{
    UpdateCoolDown(deltaTime);
    UpdateState(distanceToPlayer);
}

bool Monster::CanAttack() const
{
    return mAttackCooltimeRemain <= 0;
}

void Monster::StartAttackCooldown()
{
    mAttackCooltimeRemain = mAttackCooltime;
}

void Monster::PrintStatus() const
{
    std::cout << "=== [" << mName << "]'s status ===\n";
    std::cout << "[" << mName << "]'s hp: " << mHP << '\n';
    std::cout << "[" << mName << "]'s State: " << ToString(mState) << '\n';
    std::cout << "[" << mName << "]'s attack cooltime remain: " << mAttackCooltimeRemain << '\n';
}

void Monster::TakeDamage(uint32_t amount)
{
    if (mHP == 0 || amount == 0)
    {
        return;
    }

    if (mHP < amount)
    {
        mHP = 0;
    }
    else
    {
        mHP -= amount;
    }
}

void Monster::UpdateCoolDown(float deltaTime)
{
    if (0.f < mAttackCooltimeRemain)
    {
        mAttackCooltimeRemain -= deltaTime;
        if (mAttackCooltimeRemain < 0.f)
        {
            mAttackCooltimeRemain = 0.f;
        }
    }
}

void Monster::UpdateState(float distanceToPlayer)
{
    if (mHP <= 0)
    {
        mState = EMonsterState::Dead;
        return;
    }

    if (distanceToPlayer <= mSightRange)
    {
        if (distanceToPlayer <= mAttackRange)
        {
            if (CanAttack())
            {
                mState = EMonsterState::Attack;
            }
            else
            {
                mState = EMonsterState::Recover;
            }
        }
        else
        {
            mState = EMonsterState::Move;
        }
        return;
    }
    else
    {
        mState = EMonsterState::Idle;
    }
}

EMonsterState Monster::GetState() const
{
    return mState;
}

void Monster::Act()
{
    switch (mState)
    {
    case EMonsterState::Idle:
        std::cout << "[" << mName << "] is scratching its nostril.\n";
        break;
    case EMonsterState::Move:
        std::cout << "[" << mName << "] is moving somewhere.\n";
        break;
    case EMonsterState::Attack:
        std::cout << "[" << mName << "] attacks someone.\n";
        StartAttackCooldown();
        break;
    case EMonsterState::Recover:
        std::cout << "[" << mName << "] is recovering.\n";
        break;
    case EMonsterState::Dead:
        std::cout << "[" << mName << "] is Dead.\n";
        break;
    default:
        std::cout << "None Action.\n";
        break;
    }
}
