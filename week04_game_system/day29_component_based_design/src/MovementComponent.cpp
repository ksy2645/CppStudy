#include "MovementComponent.h"

MovementComponent::MovementComponent(const Vector2 &pos, float moveSpeed)
    : mPosition(pos), mMoveSpeed(moveSpeed)
{
    if (mMoveSpeed < 0.f)
    {
        mMoveSpeed = 0.f;
    }
}

void MovementComponent::Move(const Vector2 &targetPos, float deltaTime)
{
    if (deltaTime <= 0.f)
    {
        return;
    }

    Vector2 toTarget = targetPos - mPosition;
    float distance = toTarget.Length();
    float moveDistance = mMoveSpeed * deltaTime;

    if (distance < moveDistance)
    {
        moveDistance = distance;
    }

    mPosition = mPosition + (toTarget.Normalize() * moveDistance);
}

const Vector2 &MovementComponent::GetPosition() const
{
    return mPosition;
}

float MovementComponent::GetMoveSpeed() const
{
    return mMoveSpeed;
}
