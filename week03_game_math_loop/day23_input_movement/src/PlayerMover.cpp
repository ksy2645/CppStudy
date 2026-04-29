#include "PlayerMover.h"

#include <iostream>

PlayerMover::PlayerMover(const Vector2 &pos, float moveSpeed)
    : mPos(pos), mMoveSpeed(moveSpeed)
{
}

void PlayerMover::Update(const InputState &input, float deltaTime)
{
    Vector2 moveDir = GetMoveDirectionFromInput(input);
    mPos = mPos + moveDir * mMoveSpeed * deltaTime;
}

void PlayerMover::PrintStatus() const
{
    std::cout << "## Player Mover Status\n";
    mPos.PrintVector("Position");
    std::cout << "MoveSpeed: " << mMoveSpeed << '\n';
}

Vector2 PlayerMover::GetMoveDirectionFromInput(const InputState &input) const
{
    Vector2 dir(0.f, 0.f);
    if (input.bUp)
    {
        dir.Y += 1.f;
    }

    if (input.bDown)
    {
        dir.Y -= 1.f;
    }

    if (input.bRight)
    {
        dir.X += 1.f;
    }

    if (input.bLeft)
    {
        dir.X -= 1.f;
    }

    // if (input.bUp && !input.bDown)
    // {
    //     dir.Y = -1.f;
    // }
    // else if (!input.bUp && input.bDown)
    // {
    //     dir.Y = 1.f;
    // }
    // else
    // {
    //     dir.Y = 0.f;
    // }

    // if (input.bRight && !input.bLeft)
    // {
    //     dir.X = 1.f;
    // }
    // else if (!input.bRight && input.bLeft)
    // {
    //     dir.X = -1.f;
    // }
    // else
    // {
    //     dir.X = 0.f;
    // }

    return dir.Normalize();
}