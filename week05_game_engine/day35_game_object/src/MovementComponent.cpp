#include "MovementComponent.h"

MovementComponent::MovementComponent(const Vector2 &pos, const Vector2 &velocity)
    : mPosition(pos), mVelocity(velocity)
{
}

void MovementComponent::Update(float deltaTime)
{
    if (deltaTime <= 0)
    {
        return;
    }

    mPosition += mVelocity * deltaTime;
}

bool MovementComponent::ShouldUpdateByGameObject() const
{
    return false;
}

const Vector2 &MovementComponent::GetPosition() const
{
    return mPosition;
}
