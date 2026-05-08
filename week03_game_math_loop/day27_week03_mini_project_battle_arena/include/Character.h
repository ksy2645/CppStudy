#pragma once

#include <string>
#include <Vector2.h>
#include <cstdint>

enum class ETeam : int8_t
{
    Player,
    Enemy
};

enum class EDamageType : int8_t
{
    Physical,
    Fire,
    Ice
};

class Character
{
public:
    Character(const std::string &name,
              const Vector2 &position,
              int32_t HP,
              int32_t maxHP,
              int32_t attackPower,
              float moveSpeed,
              float attackRange,
              float attackCooltime,
              ETeam team,
              EDamageType damageType);

    void MoveFoward(float deltaTime);
    void UpdateCoolTime(float deltaTime);
    void StartAttackCoolTime();
    bool CanAttack() const;
    bool IsInAttackRange(const Character &character) const;
    void TakeDamage(int32_t amount);
    bool IsDead() const;
    void SetTarget(const Character *target);
    void PrintStatus() const;

    const Character *GetTarget() const;
    const std::string &GetName() const;
    ETeam GetTeam() const;
    EDamageType GetDamageType() const;
    const Vector2 &GetPosition() const;
    int GetAttackPower() const;

private:
    std::string mName;
    Vector2 mPosition;

    int32_t mHP;
    int32_t mMaxHP;
    int32_t mAttackPower;

    float mMoveSpeed;
    float mAttackRange;
    float mAttackCooltime;
    float mAttackCooltimeRemain;

    ETeam mTeam;
    EDamageType mDamageType;

    const Character *mTarget;
};