#pragma once

#include "Vector2.h"
#include "InputState.h"

class PlayerMover
{

public:
    PlayerMover(const Vector2 &pos, float moveSpeed);
    void Update(const InputState &input, float deltaTime);
    void PrintStatus() const;
    Vector2 GetMoveDirectionFromInput(const InputState &input) const;

private:
    Vector2 mPos;
    float mMoveSpeed;
};