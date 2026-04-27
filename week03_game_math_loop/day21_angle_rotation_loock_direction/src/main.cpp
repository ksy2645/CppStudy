#include <iostream>

#include "AngleUtility.h"
#include "Vector2.h"

void TestBasicFunctions()
{
    Vector2 playerPos(0.f, 0.f);
    Vector2 playerDir(1.f, -2.f);
    Vector2 monsterPos(15.f, 17.f);

    playerDir = playerDir.Normalize();
    Vector2 toMonsterDir = (monsterPos - playerPos).Normalize();
    toMonsterDir.PrintVector("ToMonster Vector Origin");

    float toMonsterDegree = GetAngleDegree(toMonsterDir);
    float toMonsterRadian = GetAngleRadian(toMonsterDir);
    std::cout << "ToMonster degree: " << toMonsterDegree << ", radian: " << toMonsterRadian << '\n';

    Vector2 toMonsterDirMaked = MakeDirectionFromRadian(toMonsterRadian);
    toMonsterDirMaked.PrintVector("ToMonster Vector Maked");

    float playerDirDegree = GetAngleDegree(playerDir);
    std::cout << "player direction degree: " << playerDirDegree << ", toMonster direction degree: " << toMonsterDegree << '\n';
    std::cout << "player direction diff toMonster direction degree: " << (toMonsterDegree - playerDirDegree) << '\n';
}

void TestMakeDirectoryVariableDegrees()
{
    MakeDirectionFromDegree(0.f).PrintVector("0 degree to vector");
    MakeDirectionFromDegree(45.f).PrintVector("45 degree to vector");
    MakeDirectionFromDegree(90.f).PrintVector("90 degree to vector");
    MakeDirectionFromDegree(180.f).PrintVector("180 degree to vector");
}

int main()
{
    TestBasicFunctions();
    std::cout << '\n';
    TestMakeDirectoryVariableDegrees();
    std::cout << '\n';
    return 0;
}