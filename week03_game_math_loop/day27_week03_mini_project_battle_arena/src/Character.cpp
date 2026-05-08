#include "Character.h"
#include <iostream>

#include "MathUtility.h"

Character::Character(const std::string &name,
                     const Vector2 &position,
                     int32_t HP,
                     int32_t maxHP,
                     int32_t attackPower,
                     float moveSpeed,
                     float attackRange,
                     float attackCooltime,
                     ETeam team,
                     EDamageType damageType)
    : mName(name),
      mPosition(position),
      mHP(HP),
      mMaxHP(maxHP),
      mAttackPower(attackPower),
      mMoveSpeed(moveSpeed),
      mAttackRange(attackRange),
      mAttackCooltime(attackCooltime),
      mAttackCooltimeRemain(0.f),
      mTeam(team),
      mTarget(nullptr),
      mDamageType(damageType)
{
    if (mMaxHP < 0)
    {
        mMaxHP = 1;
    }

    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }

    if (mAttackPower < 0)
    {
        mAttackPower = 0;
    }

    if (mMoveSpeed < 0.f)
    {
        mMoveSpeed = 0.f;
    }

    if (mAttackRange < 0.f)
    {
        mAttackRange = 0.f;
    }

    if (mAttackCooltime < 0.f)
    {
        mAttackCooltime = 0.f;
    }
}

void Character::MoveFoward(float deltaTime)
{
    if (nullptr == mTarget)
    {
        return;
    }

    Vector2 toTarget = mTarget->GetPosition() - mPosition;
    float distancAttackBoundary = toTarget.Length() - mAttackRange;
    if (distancAttackBoundary < 0.f)
    {
        distancAttackBoundary = 0.f;
    }

    if (MathUtility::IsNearlyZero(distancAttackBoundary))
    {
        return;
    }

    Vector2 toTargetDir = toTarget.Normalize();
    float moveDistance = mMoveSpeed * deltaTime;
    if (distancAttackBoundary < moveDistance)
    {
        moveDistance = distancAttackBoundary;
    }

    mPosition = mPosition + toTargetDir * moveDistance;
}

void Character::UpdateCoolTime(float deltaTime)
{
    if (0 < mAttackCooltimeRemain)
    {
        mAttackCooltimeRemain -= deltaTime;
    }
}

void Character::StartAttackCoolTime()
{
    mAttackCooltimeRemain = mAttackCooltime;
}

bool Character::CanAttack() const
{
    if (mAttackCooltimeRemain <= 0)
    {
        return true;
    }

    return false;
}

bool Character::IsInAttackRange(const Character &character) const
{
    float length = Vector2::Distance(character.GetPosition(), mPosition);
    return length < mAttackRange || MathUtility::IsNearlyEqual(length, mAttackRange);
}

void Character::TakeDamage(int32_t amount)
{
    if (amount < 0)
    {
        amount = 0;
    }

    if (0 == amount)
    {
        return;
    }

    mHP = mHP - amount;
    if (mHP < 0)
    {
        mHP = 0;
    }
}

bool Character::IsDead() const
{
    return mHP <= 0;
}

void Character::SetTarget(const Character *target)
{
    mTarget = target;
}

void Character::PrintStatus() const
{
    std::cout << "==== [" << mName << "]'s status ====\n";
    mPosition.PrintVector("Position");
    std::cout << "HP: " << mHP << "/" << mMaxHP << '\n';
    std::cout << "AP: " << mAttackPower << '\n';
    std::cout << "Attack Range: " << mAttackRange << '\n';
    std::cout << "Move Speed: " << mMoveSpeed << '\n';
    std::cout << "Remaing Attack Cooldown: " << mAttackCooltimeRemain << '\n';
}

const Character *Character::GetTarget() const
{
    return mTarget;
}

const std::string &Character::GetName() const
{
    return mName;
}

ETeam Character::GetTeam() const
{
    return mTeam;
}

EDamageType Character::GetDamageType() const
{
    return mDamageType;
}

const Vector2 &Character::GetPosition() const
{
    return mPosition;
}

int Character::GetAttackPower() const
{
    return mAttackPower;
}
