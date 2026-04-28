#include <iostream>
#include <vector>

#include "CollisionUtility.h"
#include "Vector2.h"

const char *GetBoolText(bool isTrue)
{
    if (isTrue)
    {
        return "True";
    }
    else
    {
        return "False";
    }
}

void TestCircleCollision()
{
    std::cout << "##### TestCircleCollision #####\n";
    Vector2 aPoint(4.f, 1.f);
    Circle circleA(Vector2(), 3.f);
    Circle circleB(Vector2(), 3.f);
    aPoint.PrintVector("aPoint Values");
    circleA.Center.PrintVector("circleA center");
    std::cout << "circleA radius: " << circleA.Radius << '\n';
    std::cout << "aPoint and circleA collision: " << GetBoolText(IsPointInsideCircle(aPoint, circleA)) << '\n';
    std::cout << '\n';

    circleA.Center.PrintVector("circleA center");
    std::cout << "circleA radius: " << circleA.Radius << '\n';
    circleB.Center.PrintVector("circleB center");
    std::cout << "circleB radius: " << circleB.Radius << '\n';
    std::cout << "circleB and circleA collision: " << GetBoolText(IsCircleOverlapping(circleB, circleA)) << '\n';
}

void TestAABBCollision()
{
    std::cout << "##### TestAABBCollision #####\n";
    Vector2 aPoint(2.f, 1.f);
    AABB aAABB(Vector2(2.f, 4.f), Vector2(3.f, 1.f));
    AABB bAABB(Vector2(0.f, 2.f), Vector2(4.f, 5.f));

    aPoint.PrintVector("aPoint values");
    aAABB.Min.PrintVector("aAABB Min");
    aAABB.Max.PrintVector("aAABB Max");
    std::cout << "aPoint and aAABB collision: " << GetBoolText(IsPointInsideAABB(aPoint, aAABB)) << '\n';

    std::cout << '\n';
    aAABB.Min.PrintVector("aAABB Min");
    aAABB.Max.PrintVector("aAABB Max");
    bAABB.Min.PrintVector("bAABB Min");
    bAABB.Max.PrintVector("bAABB Max");
    std::cout << "aAABB and bAABB collision: " << GetBoolText(IsAABBOverlapping(aAABB, bAABB)) << '\n';
}

void TestAttackRange()
{
    std::cout << "##### TestAttackRange #####\n";
    std::vector<Vector2> monsterPositions;
    monsterPositions.push_back(Vector2(3.f, 1.f));
    monsterPositions.push_back(Vector2(0.f, 0.f));
    monsterPositions.push_back(Vector2(-1.f, -3.f));
    monsterPositions.push_back(Vector2(1.f, 2.f));
    monsterPositions.push_back(Vector2(-5.f, 9.f));
    monsterPositions.push_back(Vector2(2.f, -2.f));

    Circle player(Vector2(1.f, 1.f), 3.f);

    for (const Vector2 &monsterPos : monsterPositions)
    {
        if (false == IsPointInsideCircle(monsterPos, player))
        {
            continue;
        }
        monsterPos.PrintVector("monster position in attack range");
    }
}

void TestMouseHoverAtUI()
{
    std::cout << "##### TestMouseHoverAtUI #####\n";
    std::vector<AABB> uiAABBs;
    uiAABBs.push_back(AABB(Vector2(-1.f, 2.f), Vector2(-4.f, 8.f)));
    uiAABBs.push_back(AABB(Vector2(5.f, 1.f), Vector2(-2.f, 3.f)));
    uiAABBs.push_back(AABB(Vector2(-4.f, 3.f), Vector2(1.f, 4.f)));
    uiAABBs.push_back(AABB(Vector2(2.f, 7.f), Vector2(9.f, 7.f)));

    Vector2 mousePos(-1.f, 2.f);

    for (const AABB &uiAABB : uiAABBs)
    {
        if (false == IsPointInsideAABB(mousePos, uiAABB))
        {
            continue;
        }
        std::cout << "## Mouse hover UI\n";
        uiAABB.Min.PrintVector("ui's AABB Min");
        uiAABB.Max.PrintVector("ui's AABB Max");
    }
}

int main()
{
    TestCircleCollision();
    std::cout << '\n';
    TestAABBCollision();
    std::cout << '\n';
    TestAttackRange();
    std::cout << '\n';
    TestMouseHoverAtUI();
    return 0;
}