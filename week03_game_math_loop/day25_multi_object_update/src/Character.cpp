#include "Character.h"
#include <iostream>

#include "MathUtility.h"

Character::Character(const std::string &name,
                     const Vector2 &pos,
                     int32_t HP,
                     int32_t maxHP,
                     int32_t attackPower,
                     float moveSpeed,
                     float attackRange,
                     float attackCooldownTime,
                     ETeam team)
    : mName(name),
      mPos(pos),
      mHP(HP),
      mMaxHP(maxHP),
      mAttackPower(attackPower),
      mMoveSpeed(moveSpeed),
      mAttackRange(attackRange),
      mAttackCooldownRemain(0.f),
      mAttackCooldownTime(attackCooldownTime),
      mTeam(team)
{
    if (mMaxHP < 0)
    {
        mMaxHP = 1;
    }

    if (mHP < 0)
    {
        mHP = 0;
    }

    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }

    if (mAttackPower < 0)
    {
        mAttackPower = 0;
    }

    if (mMoveSpeed < 0)
    {
        mMoveSpeed = 0;
    }

    if (mAttackRange < 0)
    {
        mAttackRange = 0;
    }
}

void Character::MoveToward(const Vector2 &targetPos, float deltaTime)
{
    if (IsDead())
    {
        return;
    }

    const Vector2 toTarget = targetPos - mPos;
    const float distanceToAttackBound = toTarget.Length() - mAttackRange;
    if (distanceToAttackBound < 0.f || MathUtility::IsNearlyZero(distanceToAttackBound))
    {
        return;
    }

    const Vector2 toTargetDir = toTarget.Normalize();
    float moveDistance = mMoveSpeed * deltaTime;
    if (distanceToAttackBound < moveDistance)
    {
        moveDistance = distanceToAttackBound;
    }

    mPos = mPos + toTargetDir * moveDistance;
}

bool Character::TryAttack(Character &target)
{
    if (target.IsDead())
    {
        return false;
    }

    if (mTeam == target.GetTeam())
    {
        return false;
    }

    if (false == IsInAttackRange(target))
    {
        return false;
    }

    if (0.f < mAttackCooldownRemain)
    {
        return false;
    }

    // target.TakeDamage(mAttackPower);
    mAttackCooldownRemain = mAttackCooldownTime;
    return true;
}

void Character::TakeDamage(int32_t amount)
{
    if (IsDead())
    {
        return;
    }

    if (amount < 0 || MathUtility::IsNearlyZero(amount))
    {
        amount = 0;
    }

    // if want to do something without taking damage, do it here.

    if (0 == amount)
    {
        return;
    }

    mHP -= amount;
    if (mHP < 0)
    {
        mHP = 0;
    }
}

void Character::UpdateCooldown(const float deltaTime)
{
    mAttackCooldownRemain -= deltaTime;
    if (mAttackCooldownRemain < 0)
    {
        mAttackCooldownRemain = 0.f;
    }
}

bool Character::IsInAttackRange(const Character &target) const
{
    const float distance = Vector2::Distance(mPos, target.mPos);
    return distance < mAttackRange || MathUtility::IsNearlyEqual(distance, mAttackRange);
}

bool Character::IsDead() const
{
    return mHP <= 0;
}

void Character::PrintStatus() const
{
    std::cout << "==== [" << mName << "]'s status ====\n";
    mPos.PrintVector("Position");
    std::cout << "HP: " << mHP << "/" << mMaxHP << '\n';
    std::cout << "AP: " << mAttackPower << '\n';
    std::cout << "Attack Range: " << mAttackRange << '\n';
    std::cout << "Move Speed: " << mMoveSpeed << '\n';
    std::cout << "Remaing Attack Cooldown: " << mAttackCooldownRemain << '\n';
}

const std::string &Character::GetName() const
{
    return mName;
}

const Vector2 &Character::GetPos() const
{
    return mPos;
}

int32_t Character::GetAttackPower() const
{
    return mAttackPower;
}

ETeam Character::GetTeam() const
{
    return mTeam;
}
