#pragma once
#include "Vector2.h"

class MovementComponent
{
public:
    MovementComponent(const Vector2 &pos, float moveSpeed);
    void Move(const Vector2 &targetPos, float deltaTime);

    const Vector2 &GetPosition() const;
    float GetMoveSpeed() const;

private:
    Vector2 mPosition;
    float mMoveSpeed;
};