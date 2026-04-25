#include <iostream>
#include <string>

#include "LerpUtility.h"
#include "Vector2.h"

float AbsDiff(float a, float b)
{
    float rv = b - a;
    if (rv < 0)
    {
        rv = -rv;
    }
    return rv;
}

void TestLinearMoveToTarget()
{
    std::cout << "##### TestLinearMoveToTarget #####\n";
    Vector2 playerPos(1.f, 1.f);
    Vector2 targetPos(10.f, 5.f);
    Vector2 startPos = playerPos;

    for (int ii = 0; ii < 13; ++ii)
    {
        float t = 0.1f * static_cast<float>(ii);
        playerPos = LerpClamped(startPos, targetPos, t);
        playerPos.PrintVector((std::string("t = ") + std::to_string(t)).c_str());
    }
}

void TestSmoothlyMoveToTarget()
{
    std::cout << "##### TestSmoothlyMoveToTarget #####\n";
    Vector2 playerPos(1.f, 1.f);
    Vector2 targetPos(10.f, 5.f);
    for (int ii = 0; ii < 11; ++ii)
    {
        playerPos = LerpClamped(playerPos, targetPos, 0.25f);
        playerPos.PrintVector("Current Player Pos");
    }
}

void TestLerpHP()
{
    float realHP = 40.f;
    float visibleHP = 100.f;
    float t = 0.25f;
    for (int frame = 0; frame < 200; ++frame)
    {
        visibleHP = LerpClamped(visibleHP, realHP, t);
        std::cout << "visibleHP: " << visibleHP << '\n';
        if (AbsDiff(visibleHP, realHP) <= 0.01f)
        {
            visibleHP = realHP;
            std::cout << "[Sticky!!!] at frame #" << frame << '\n';
            break;
        }
    }

    std::cout << "visibleHP: " << visibleHP << '\n';
}

void TestLerpHPInTick()
{
    int fps = 3;
    int frameCount = 300;
    float deltaTime = 1.f / static_cast<float>(fps);
    float realHP = 40.f;
    float visibleHP = 100.f;
    float t = 0.25f;
    for (int frame = 0; frame < frameCount; ++frame)
    {
        visibleHP = LerpClamped(visibleHP, realHP, t * deltaTime);
        std::cout << "visibleHP: " << visibleHP << '\n';
        if (AbsDiff(visibleHP, realHP) <= 0.01f)
        {
            visibleHP = realHP;
            std::cout << "[Sticky!!!] at frame #" << frame << '\n';
            break;
        }
    }

    std::cout << "visibleHP: " << visibleHP << '\n';
}

int main()
{
    TestLinearMoveToTarget();
    std::cout << '\n';
    TestSmoothlyMoveToTarget();
    std::cout << '\n';
    TestLerpHP();
    std::cout << '\n';
    TestLerpHPInTick();
    return 0;
}