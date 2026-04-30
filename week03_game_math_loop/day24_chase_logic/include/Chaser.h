#pragma once

#include <string>
#include "Vector2.h"

enum class EChaserState
{
    None,
    Idle,
    Chase,
    Attack,
    Lost
};

class Chaser
{
public:
    Chaser(const std::string &name, const Vector2 &pos, float speed, float chaserRadius, float attackRadius);
    void Update(const Vector2 &targetPos, float deltaTime);
    void Move(const Vector2 &targetPos, float deltaTime);
    void Attack();
    void UpdateState(float targetDistance);
    void Print() const;

private:
    std::string mName;
    Vector2 mPos;
    Vector2 mLastMoveDir;
    float mSpeed;
    float mChaserRadius;
    float mAttackRadius;
    EChaserState mState;
};