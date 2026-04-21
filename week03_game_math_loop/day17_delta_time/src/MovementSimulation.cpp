#include "MovementSimulation.h"
#include "Vector2.h"

float MoveWithoutDeltaTime(float startPosition, float speed, int frameCount)
{
    float movePosition = startPosition;
    for (int ii = 0; ii < frameCount; ++ii)
    {
        movePosition += speed;
    }

    return movePosition;
}

float MoveWithDeltaTime(float startPosition, float speed, int frameCount, float deltaTime)
{
    float movePosition = startPosition;
    for (int ii = 0; ii < frameCount; ++ii)
    {
        movePosition += speed * deltaTime;
    }

    return movePosition;
}

Vector2 MoveWithoutDeltaTime(const Vector2 &startPosition, const Vector2 &direction, float speed, int frameCount)
{
    Vector2 movePosition = startPosition;
    for (int ii = 0; ii < frameCount; ++ii)
    {
        movePosition = movePosition + direction * speed;
    }

    return movePosition;
}

Vector2 MoveWithDeltaTime(const Vector2 &startPosition, const Vector2 &direction, float speed, int frameCount, float deltaTime)
{
    Vector2 movePosition = startPosition;
    for (int ii = 0; ii < frameCount; ++ii)
    {
        movePosition = movePosition + direction * speed * deltaTime;
    }

    return movePosition;
}
