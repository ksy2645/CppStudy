#include "MonsterStateMachine.h"

#include <iostream>

Monster::Monster(int32_t hp, const std::string &name, const Vector2 &pos, const Vector2 &dir)
    : mHP(hp),
      mName(name),
      mPos(pos),
      mDir(dir),
      mState(EMonsterState::Idle),
      mMoveSpeed(4.f),
      mAttackCoolTime(1.f),
      mLastAttackTime(0)
{
}

void Monster::UpdateState(float curTime, const Vector2 *targetPos)
{
    if (mHP <= 0)
    {
        mState = EMonsterState::Dead;
        return;
    }

    if (targetPos == nullptr || false == CanSeeTarget(targetPos))
    {
        mState = EMonsterState::Idle;
        return;
    }

    float distanceToTarget = Vector2::Distance(mPos, *targetPos);
    if (distanceToTarget <= 5.f)
    {
        const float elapsed = curTime - mLastAttackTime;
        if (mAttackCoolTime < elapsed)
        {
            mState = EMonsterState::Attack;
            mLastAttackTime = curTime;
        }
        else
        {
            mState = EMonsterState::Idle;
        }
    }
    else
    {
        mState = EMonsterState::Move;
    }
}

bool Monster::CanSeeTarget(const Vector2 *targetPos) const
{
    if (targetPos == nullptr)
    {
        return false;
    }
    const float sightRange = 15.f;
    Vector2 toTarget = *targetPos - mPos;
    float dot = mDir.DotNormalized(toTarget);
    EDirection dir = GetDirection(dot);
    return (dir == EDirection::Front && toTarget.Length() <= sightRange);
}

EDirection Monster::GetDirection(float dot) const
{
    if (0.7 <= dot)
    {
        return EDirection::Front;
    }
    else if (dot <= -0.1)
    {
        return EDirection::Back;
    }

    return EDirection::Side;
}

void Monster::PrintStatus() const
{
    std::cout << "=== [" << mName << "]'s status ===\n";
    std::cout << "[" << mName << "]'s hp: " << mHP << '\n';
    mPos.PrintVector(("[" + mName + "]'s Pos").c_str());
    mDir.PrintVector(("[" + mName + "]'s Dir").c_str());
    std::cout << "[" << mName << "]'s State: " << ToString(mState) << '\n';
}

void Monster::Act() const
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
        break;
    case EMonsterState::Dead:
        std::cout << "[" << mName << "] is Dead.\n";
        break;
    default:
        std::cout << "None\n";
        break;
    }
}

void Monster::MoveToTarget(const Vector2 &targetPos, float deltaTime)
{
    Vector2 toTarget = targetPos - mPos;
    mDir = toTarget.Normalize();
    mPos = mPos + (mDir * mMoveSpeed * deltaTime);
}

EMonsterState Monster::GetState() const
{
    return mState;
}

const char *ToString(const EMonsterState monsterState)
{
    switch (monsterState)
    {
    case EMonsterState::Idle:
        return "Idle";
        break;
    case EMonsterState::Move:
        return "Move";
        break;
    case EMonsterState::Attack:
        return "Attack";
        break;
    case EMonsterState::Dead:
        return "Dead";
        break;
    default:
        return "None";
        break;
    }
    return "None";
}
