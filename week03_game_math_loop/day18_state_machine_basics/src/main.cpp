#include "MonsterStateMachine.h"
#include <iostream>
#include "Vector2.h"

void UpdateMonsterStateAndAct(Monster &monster, const Vector2 &targetPos)
{
    monster.UpdateState(0.f, &targetPos);
    monster.PrintStatus();
    monster.Act();
}

void TestMonsterState()
{
    std::cout << "##### TestMonsterState #####\n";
    Vector2 player1(12.f, 15.f);
    Vector2 player2(0.f, 0.f);
    Vector2 player3(0.f, -2.f);
    Vector2 player4(-1.5f, -6.f);
    Monster monster1(100, "Goblin", Vector2(-1.4f, -5.f), Vector2(0.3f, 0.7f));
    Monster monster2(0, "Orc", Vector2(5.f, 2.f), Vector2(0.1f, -0.1f));

    UpdateMonsterStateAndAct(monster1, player1);
    std::cout << '\n';
    UpdateMonsterStateAndAct(monster1, player2);
    std::cout << '\n';
    UpdateMonsterStateAndAct(monster1, player3);
    std::cout << '\n';
    UpdateMonsterStateAndAct(monster1, player4);
    std::cout << '\n';
    UpdateMonsterStateAndAct(monster2, player4);
}

Monster gMonster(100, "Goblin", Vector2(-1.4f, -5.f), Vector2(0.3f, 0.7f));
Vector2 gPlayerPos(5.f, 5.f);

void Tick(float curTime, float deltaTime)
{
    gMonster.UpdateState(curTime, &gPlayerPos);
    if (gMonster.GetState() == EMonsterState::Move)
    {
        gMonster.MoveToTarget(gPlayerPos, deltaTime);
    }
    gMonster.PrintStatus();
}

void TestPerFrame()
{
    std::cout << "##### TestPerFrame #####\n";
    const int fps = 1;
    const float totalTime = 8.f;
    float curTime = 0;
    float deltaTime = 1.f / static_cast<int>(fps);
    const int totalFrame = static_cast<int>(totalTime / deltaTime);
    int curFrame = 0;
    while (curFrame < totalFrame)
    {
        curTime += deltaTime;
        Tick(curTime, deltaTime);
        curFrame++;
    }
}

int main()
{
    // TestMonsterState();
    std::cout << "\n\n";
    TestPerFrame();
    return 0;
}