#pragma once

#include <string>
#include <cstdint>

#include "Vector2.h"

enum class ETeam
{
    Player,
    Enemy
};

enum class EDamageType
{
    Physical,
    Fire,
    Ice
};

class Character
{
public:
    Character(const std::string &name,
              const Vector2 &pos,
              int32_t HP,
              int32_t maxHP,
              int32_t attackPower,
              EDamageType damageType,
              float moveSpeed,
              float attackRange,
              float attackCooldownTime,
              ETeam team);

    void MoveToward(const Vector2 &targetPos, float deltaTime);
    bool CanAttack(Character &target);
    void TakeDamage(int32_t amount, EDamageType damageType);
    void UpdateCooldown(const float deltaTime);
    bool IsInAttackRange(const Character &target) const;
    bool IsDead() const;
    void PrintStatus() const;
    void SetTarget(const Character *target);
    void StartAttackCoolTime();
    const Character *GetTarget() const;
    const std::string &GetName() const;
    const Vector2 &GetPos() const;
    int32_t GetAttackPower() const;
    EDamageType GetDamageType() const;
    ETeam GetTeam() const;

private:
    Vector2 mPos;
    std::string mName;
    int32_t mHP;
    int32_t mMaxHP;
    int32_t mAttackPower;
    EDamageType mDamageType;
    float mMoveSpeed;
    float mAttackRange;
    float mAttackCooldownRemain;
    float mAttackCooldownTime;
    ETeam mTeam;
    const Character *mTarget;
};