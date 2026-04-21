#include "MovementSimulation.h"
#include <iostream>

#include "Vector2.h"

void TestMovement(float speed, int fps, float totalTime)
{
    std::cout << "=== TestMovement ===\n";
    float deltaTime = 1.f / static_cast<float>(fps);
    int frameCount = static_cast<int>(totalTime * fps);
    std::cout << "Speed: " << speed << '\n';
    std::cout << "FPS: " << fps << '\n';
    std::cout << "TotalTime: " << totalTime << '\n';

    float lastPositionWithoutDeltaTime = MoveWithoutDeltaTime(0.f, speed, frameCount);
    float lastPositionWithDeltaTime = MoveWithDeltaTime(0.f, speed, frameCount, deltaTime);

    std::cout << "Without Delta Time Result: " << lastPositionWithoutDeltaTime << '\n';
    std::cout << "With Delta Time Result: " << lastPositionWithDeltaTime << '\n';
}

void TestMovementVector2(float speed, int fps, float totalTime)
{
    std::cout << "=== TestMovementVector2 ===\n";
    float deltaTime = 1.f / static_cast<float>(fps);
    int frameCount = static_cast<int>(totalTime * fps);
    Vector2 startPos(0.f, 0.f);
    Vector2 direction = Vector2(0.2, 0.6).Normalize();
    std::cout << "Speed: " << speed << '\n';
    std::cout << "FPS: " << fps << '\n';
    std::cout << "TotalTime: " << totalTime << '\n';

    Vector2 lastPositionWithoutDeltaTime = MoveWithoutDeltaTime(startPos, direction, speed, frameCount);
    Vector2 lastPositionWithDeltaTime = MoveWithDeltaTime(startPos, direction, speed, frameCount, deltaTime);

    lastPositionWithoutDeltaTime.PrintVector("Without Delta Time Result");
    lastPositionWithDeltaTime.PrintVector("With Delta Time Result");
}

int main()
{
    float speed = 5.f;
    float totalTime = 3.f;
    TestMovement(speed, 24, totalTime);
    std::cout << '\n';
    TestMovement(speed, 30, totalTime);
    std::cout << '\n';
    TestMovement(speed, 60, totalTime);
    std::cout << '\n';
    TestMovement(speed, 75, totalTime);
    std::cout << '\n';
    TestMovement(speed, 120, totalTime);

    std::cout << "\n\n";
    TestMovementVector2(speed, 24, totalTime);
    std::cout << '\n';
    TestMovementVector2(speed, 30, totalTime);
    std::cout << '\n';
    TestMovementVector2(speed, 60, totalTime);
    std::cout << '\n';
    TestMovementVector2(speed, 75, totalTime);
    std::cout << '\n';
    TestMovementVector2(speed, 120, totalTime);
    return 0;
}