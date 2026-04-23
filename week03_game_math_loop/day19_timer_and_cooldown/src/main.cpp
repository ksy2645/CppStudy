#include <iostream>
#include <vector>

#include "MonsterCooldown.h"

Monster gMonster("Goblin", 100);
std::vector<Monster> gMonsters;

void Tick(float deltaTime)
{
    gMonster.Update(deltaTime, 2.f);
    gMonster.PrintStatus();
    gMonster.Act();
}

void TestPerFrame()
{
    std::cout << "##### TestPerFrame #####\n";
    const int fps = 1;
    const float totalTime = 8.f;
    float deltaTime = 1.f / static_cast<int>(fps);
    const int totalFrame = static_cast<int>(totalTime / deltaTime);
    int curFrame = 0;
    while (curFrame < totalFrame)
    {
        Tick(deltaTime);
        std::cout << '\n';
        curFrame++;
    }

    gMonster.TakeDamage(101);
    gMonster.Update(deltaTime, 2.f);
    gMonster.PrintStatus();
    gMonster.Act();
}

int main()
{
    TestPerFrame();
    return 0;
}