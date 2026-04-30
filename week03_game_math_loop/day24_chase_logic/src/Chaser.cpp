#include "Chaser.h"

#include <iostream>

constexpr float EPSILON = 1e-4f;

static bool IsNearlyEqual(float a, float b, float epsilon = EPSILON)
{
    float c = b - a;
    if (c < 0)
    {
        c = -c;
    }

    return c <= epsilon;
}

static bool IsNearlyZero(float a, float epsilon = EPSILON)
{
    if (a < 0)
    {
        a = -a;
    }

    return a <= epsilon;
}

static const char *ToString(EChaserState state)
{
    switch (state)
    {
    case EChaserState::Idle:
        return "Idle";
        break;
    case EChaserState::Chase:
        return "Chase";
        break;
    case EChaserState::Attack:
        return "Attack";
        break;
    case EChaserState::Lost:
        return "Lost";
        break;

    default:
        return "None";
        break;
    }
}

Chaser::Chaser(const std::string &name, const Vector2 &pos, float speed, float chaserRadius, float attackRadius)
    : mName(name), mPos(pos), mSpeed(speed), mChaserRadius(chaserRadius), mAttackRadius(attackRadius), mState(EChaserState::Idle)
{
    if (mSpeed < 0.f)
    {
        mSpeed = 0.f;
    }

    if (mChaserRadius < 0.f)
    {
        mChaserRadius = 0.f;
    }

    if (mAttackRadius < 0.f)
    {
        mAttackRadius = 0.f;
    }
    else if (mChaserRadius < mAttackRadius)
    {
        mAttackRadius = mChaserRadius;
    }
}

void Chaser::Update(const Vector2 &targetPos, float deltaTime)
{
    if (deltaTime < 0.f)
    {
        deltaTime = 0.f;
    }

    // Try Move
    Vector2 toTarget = targetPos - mPos;
    float targetDistance = toTarget.Length();
    UpdateState(targetDistance);
    if (mState == EChaserState::Chase)
    {
        Move(targetPos, deltaTime);
    }

    // Try Attack
    toTarget = targetPos - mPos;
    targetDistance = toTarget.Length();
    UpdateState(targetDistance);
    if (mState == EChaserState::Attack)
    {
        Attack();
    }
}

void Chaser::Move(const Vector2 &targetPos, float deltaTime)
{
    Vector2 toTarget = targetPos - mPos;
    float distance = toTarget.Length();
    Vector2 toTargetDir = toTarget.Normalize();
    float distanceDiffAttackRange = distance - mAttackRadius;
    if (distanceDiffAttackRange < 0.f)
    {
        distanceDiffAttackRange = 0.f;
    }

    if (IsNearlyZero(distanceDiffAttackRange))
    {
        return;
    }

    float moveLength = mSpeed * deltaTime;
    if (distanceDiffAttackRange < moveLength || IsNearlyEqual(distanceDiffAttackRange, moveLength))
    {
        moveLength = distanceDiffAttackRange;
    }

    mPos = mPos + (toTargetDir * moveLength);
    mLastMoveDir = toTargetDir;
}

void Chaser::Attack()
{
    std::cout << "Need Attack implement" << '\n';
}

void Chaser::UpdateState(float targetDistance)
{
    if (mChaserRadius < targetDistance)
    {
        if (mState == EChaserState::Chase)
        {
            mState = EChaserState::Lost;
        }
        else
        {
            mState = EChaserState::Idle;
        }
        return;
    }

    if (targetDistance < mAttackRadius || IsNearlyEqual(targetDistance, mAttackRadius))
    {
        mState = EChaserState::Attack;
        return;
    }

    mState = EChaserState::Chase;
}

void Chaser::Print() const
{
    std::cout << "== [" << mName << "]'s status ==\n";
    mPos.PrintVector("Position");
    std::cout << "State: " << ToString(mState) << '\n';
}
