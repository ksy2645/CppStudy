#include <iostream>
#include <vector>

#include "Chaser.h"
#include "Vector2.h"

void TestChaserBaisic()
{
    std::cout << "##### TestChaserBaisic #####\n";
    Chaser chaser("Chaser", Vector2(), 5.f, 30.f, 3.f);
    Vector2 targetPos(15.f, 10.f);

    chaser.Print();
    targetPos.PrintVector("TargetPos");
    const int fps = 10;
    const int totalFrame = 40;
    float deltaTime = 1.f / static_cast<float>(fps);
    float curTime = 0.f;
    int curFrame = 0;
    for (int ii = 0; ii < totalFrame; ++ii)
    {
        curTime += deltaTime;
        curFrame++;
        std::cout << "curTime: " << curTime << ", curFrame: " << curFrame << '\n';

        targetPos = targetPos + Vector2(1.f, 0.f) * 0.1f * deltaTime;

        chaser.Update(targetPos, deltaTime);
        chaser.Print();
    }
}

void UpdateChasers(std::vector<Chaser> &chasers, const Vector2 &targetPos, float deltaTime)
{
    for (Chaser &chaser : chasers)
    {
        chaser.Update(targetPos, deltaTime);
        chaser.Print();
    }
}

void TestMultipleChaser()
{
    std::cout << "##### TestMultipleChaser #####\n";
    std::vector<Chaser> chasers;
    chasers.push_back(Chaser("Chaser1", Vector2(-1.f, 5.f), 5.f, 30.f, 3.f));
    chasers.push_back(Chaser("Chaser2", Vector2(20.f, 15.f), 5.f, 15.f, 5.f));
    chasers.push_back(Chaser("Chaser3", Vector2(12.f, 5.f), 3.f, 12.f, 8.f));
    chasers.push_back(Chaser("Chaser4", Vector2(13.f, 11.f), 12.f, 16.f, 3.f));
    Vector2 targetPos(15.f, 10.f);
    targetPos.PrintVector("TargetPos");

    const int fps = 10;
    const int totalFrame = 40;
    float deltaTime = 1.f / static_cast<float>(fps);
    float curTime = 0.f;
    int curFrame = 0;
    for (int ii = 0; ii < totalFrame; ++ii)
    {
        curTime += deltaTime;
        curFrame++;
        std::cout << "curTime: " << curTime << ", curFrame: " << curFrame << '\n';

        targetPos = targetPos + Vector2(1.f, 0.f) * 0.1f * deltaTime;

        UpdateChasers(chasers, targetPos, deltaTime);
    }
}

int main()
{
    TestChaserBaisic();
    std::cout << '\n';
    TestMultipleChaser();
    return 0;
}