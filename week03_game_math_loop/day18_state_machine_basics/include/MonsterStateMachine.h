#pragma once

#include <cstdint>
#include <string>

#include "Vector2.h"

enum class EMonsterState
{
    None,
    Idle,
    Move,
    Attack,
    Dead
};

enum class EDirection
{
    Front,
    Back,
    Side
};

class Monster
{
public:
    Monster(int32_t hp, const std::string &name, const Vector2 &pos, const Vector2 &dir);
    void UpdateState(float curTime, const Vector2 *targetPos);
    bool CanSeeTarget(const Vector2 *targetPos) const;
    EDirection GetDirection(float dot) const;
    void PrintStatus() const;
    void Act() const;
    void MoveToTarget(const Vector2 &targetPos, float deltaTime);
    EMonsterState GetState() const;

private:
    int32_t mHP;
    const std::string mName;
    EMonsterState mState;
    Vector2 mPos;
    Vector2 mDir;
    float mMoveSpeed;
    float mAttackCoolTime;
    float mLastAttackTime;
};

const char *ToString(const EMonsterState monsterState);