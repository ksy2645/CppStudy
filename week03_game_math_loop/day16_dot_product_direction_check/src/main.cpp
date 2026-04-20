#include "Vector2.h"
#include <iostream>
#include <string>
#include <vector>
#include <optional>

bool IsInSight(const float dot, const float distance)
{
    const float sightRange = 6.f;
    return 0.7 <= dot && distance <= sightRange;
}

const char *GetDirectionStr(const float dot)
{

    if (0.7f <= dot)
    {
        return "Front";
    }
    else if (dot < -0.1f)
    {
        return "Back";
    }

    return "Side";
}

void PrintToTargetDirection(const Vector2 &srcPos, const Vector2 &srcDir, const Vector2 &targetPos, const char *srcName, const char *targetName)
{
    Vector2 toTarget = targetPos - srcPos;
    float dot = srcDir.DotNormalized(toTarget);
    std::cout << "dot value: " << dot << '\n';
    std::cout << srcName << " to " << targetName << " direction is " << GetDirectionStr(dot) << '\n';
    if (IsInSight(dot, toTarget.Length()))
    {
        std::cout << srcName << " can see  " << targetName << ".\n";
    }
    else
    {
        std::cout << srcName << " cannot see  " << targetName << ".\n";
    }
}

void TestToTargetDirction()
{
    std::cout << "=== TestToTargetDirection ===\n";
    Vector2 playerPos(0.f, 0.f);
    Vector2 playerDir(0.3f, 0.7f);

    Vector2 monsterPos1(10.f, 0.f);
    Vector2 monsterPos2(0.f, 5.f);
    Vector2 monsterPos3(-5.f, 0.f);

    PrintToTargetDirection(playerPos, playerDir, monsterPos1, "Player", "Monster1");
    std::cout << '\n';
    PrintToTargetDirection(playerPos, playerDir, monsterPos2, "Player", "Monster2");
    std::cout << '\n';
    PrintToTargetDirection(playerPos, playerDir, monsterPos3, "Player", "Monster3");
}

void TestFindMostFrontTarget()
{
    std::cout << "=== TestFindMostFrontTarget ===\n";
    std::vector<Vector2> monsterPoses;
    Vector2 playerPos(-1.f, 0.f);
    Vector2 playerDir(0.3f, 0.7f);

    monsterPoses.push_back(Vector2(10.f, 0.f));
    monsterPoses.push_back(Vector2(0.f, 5.f));
    monsterPoses.push_back(Vector2(-5.f, 3.f));
    monsterPoses.push_back(Vector2(-5.f, 17.f));
    monsterPoses.push_back(Vector2(8.f, 11.f));

    // std::optional<float> minDot;
    float maxDot = 0.f;
    const Vector2 *mostFrontMonsterPos = nullptr;
    for (const Vector2 &monsterPos : monsterPoses)
    {
        Vector2 toTarget = monsterPos - playerPos;
        float dot = playerDir.DotNormalized(toTarget);
        if (mostFrontMonsterPos == nullptr || maxDot < dot)
        {
            mostFrontMonsterPos = &monsterPos;
            maxDot = dot;
        }
    }

    std::cout << "Most Front Monster's dot: " << maxDot << '\n';
}

int main()
{
    TestToTargetDirction();
    std::cout << '\n';
    TestFindMostFrontTarget();

    return 0;
}