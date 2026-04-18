#include <iostream>
#include <vector>

#include "Vector2.h"

bool FloatEqual(float a, float b, float epsilon = 1e-4f)
{
    float diff = a - b;
    if (diff < 0.0f)
    {
        diff = -diff;
    }

    return diff <= epsilon;
}

void PrintVector(const char *str, const Vector2 &vec)
{
    std::cout << str << ": (" << vec.X << ", " << vec.Y << ")\n";
}

void TestBasicFunc()
{
    std::cout << "##### TestBasicFunc #####\n";
    Vector2 playerPos(3, 6);
    Vector2 monsterPos(16, 12);

    Vector2 distVec = monsterPos.Subtract(playerPos);
    // PrintVector("monsterPos subtract playerPos", distVec);
    distVec.PrintVector("monsterPos subtract playerPos");

    Vector2 direction = distVec.Normalize();
    // PrintVector("Player to Monster direction", direction);
    direction.PrintVector("Player to Monster direction");

    float distance1 = distVec.Length();
    float distance2 = Vector2::Distance(playerPos, monsterPos);
    std::cout << "Player to Monster distance: Length(): " << distance1 << ", Vector2::Distance: " << distance2 << "\n";

    Vector2 mulVec(3, 8);
    mulVec = mulVec.Multiply(4);
    // PrintVector("Multiply Vector", mulVec);
    mulVec.PrintVector("Multiply Vector");
}

bool IsAttackable(const float distLength, const float allowAttackDis)
{
    if (distLength < allowAttackDis || FloatEqual(distLength, allowAttackDis))
    {
        return true;
    }

    return false;
}

bool IsAttackable(const Vector2 &a, const Vector2 &b, const float allowAttackDis)
{
    Vector2 tmp = a;
    float distLength = tmp.Subtract(b).Length();

    return IsAttackable(distLength, allowAttackDis);
}

void TestCloseOneStep()
{
    std::cout << "##### TestCloseOneStep #####\n";
    Vector2 playerPos(3, 6);
    Vector2 monsterPos(16, 12);
    const float oneStepLength = 5.f;

    playerPos.PrintVector("Player Position");
    monsterPos.PrintVector("Monster Position");

    Vector2 directionToPlayer = monsterPos.Subtract(playerPos).Normalize();

    bool isReached = false;
    bool isAttackable = false;
    float commitStepLenght = 0.f;
    const float allowAttackDis = 5.f;
    int stepCount = 0;
    while (!isReached)
    {
        ++stepCount;
        Vector2 distVec = monsterPos.Subtract(playerPos);
        const float distLength = distVec.Length();

        // walk
        float tempDis = distLength - allowAttackDis;
        if (tempDis < oneStepLength)
        {
            commitStepLenght = tempDis;
            isReached = true;
        }
        else
        {
            commitStepLenght = oneStepLength;
        }

        // attackalbeCheck
        if (IsAttackable(distLength - commitStepLenght, allowAttackDis))
        {
            isAttackable = true;
        }

        std::cout << "# " << stepCount << " The monster gets one step closer.\n";
        std::cout << "distance moved: " << commitStepLenght << '\n';
        monsterPos = monsterPos.Subtract(directionToPlayer.Multiply(commitStepLenght));
        monsterPos.PrintVector("Monster Position");
    }
    std::cout << "The player and the monster encountered each other.\n";
    std::cout << "The monster walked " << stepCount << ".\n";
}

void TestOperator()
{
    std::cout << "##### TestOperator #####\n";
    Vector2 a(1.2, 56.3);
    Vector2 b(22.4, 6.1);
    a.PrintVector("a: ");
    b.PrintVector("b: ");
    Vector2 c = a + b;
    Vector2 d = a - b;
    c.PrintVector("c: ");
    d.PrintVector("d: ");
    a = a - b;
    a.PrintVector("a: ");
    b = b - b;
    b.PrintVector("b: ");
}

void TestFindClosestMonster()
{
    std::cout << "##### TestFindClosestMonster #####\n";
    Vector2 playerPos(45.f, 50.f);
    std::vector<Vector2> monsterPoses;
    monsterPoses.push_back(Vector2(3.f, 33.f));
    monsterPoses.push_back(Vector2(2.5f, 117.f));
    monsterPoses.push_back(Vector2(56.3f, 123.f));
    monsterPoses.push_back(Vector2(322.f, 6.f));
    monsterPoses.push_back(Vector2(-12.f, 55.f));

    float compareDis = Vector2::Distance(playerPos, monsterPoses[0]);
    const Vector2 *foundPos = &monsterPoses[0];
    for (const Vector2 &monsterPos : monsterPoses)
    {
        float dis = Vector2::Distance(playerPos, monsterPos);
        if (dis < compareDis)
        {
            foundPos = &monsterPos;
            compareDis = dis;
        }
    }

    foundPos->PrintVector("Found Closest MonsterPos");
}

int main()
{
    TestBasicFunc();
    std::cout << '\n';
    TestCloseOneStep();
    std::cout << '\n';
    TestOperator();
    std::cout << '\n';
    TestFindClosestMonster();
    return 0;
}