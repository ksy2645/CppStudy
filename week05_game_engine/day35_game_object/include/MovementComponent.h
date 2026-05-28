#pragma once

#include <string>

#include "Component.h"
#include "Vector2.h"

class MovementComponent : public Component
{
public:
    MovementComponent(const Vector2 &pos, const Vector2 &velocity);
    void Update(float deltaTime) override;
    bool ShouldUpdateByGameObject() const override;

    const Vector2 &GetPosition() const;

private:
    Vector2 mPosition;
    Vector2 mVelocity;
};