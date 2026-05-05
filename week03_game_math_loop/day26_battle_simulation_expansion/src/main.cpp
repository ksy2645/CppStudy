#include <iostream>
#include <cstdint>

#include "Vector2.h"
#include "BattleSimulation.h"
#include "Character.h"

int main()
{
    BattleSimulation simulation;
    simulation.AddCharacter(Character("Player",
                                      Vector2(20.f, 30.f),
                                      100,
                                      100,
                                      100.f,
                                      EDamageType::Physical,
                                      5.f,
                                      3.f,
                                      0.5f,
                                      ETeam::Player));
    simulation.AddCharacter(Character("Monster1",
                                      Vector2(),
                                      100,
                                      100,
                                      5.f,
                                      EDamageType::Fire,
                                      10.f,
                                      3.f,
                                      2.f,
                                      ETeam::Enemy));
    simulation.AddCharacter(Character("Monster2",
                                      Vector2(),
                                      0,
                                      100,
                                      5.f,
                                      EDamageType::Physical,
                                      10.f,
                                      3.f,
                                      2.f,
                                      ETeam::Enemy));
    simulation.AddCharacter(Character("Monster3",
                                      Vector2(),
                                      0,
                                      100,
                                      5.f,
                                      EDamageType::Physical,
                                      10.f,
                                      3.f,
                                      2.f,
                                      ETeam::Enemy));
    simulation.AddCharacter(Character("Monster4",
                                      Vector2(),
                                      100,
                                      100,
                                      3.f,
                                      EDamageType::Ice,
                                      20.f,
                                      3.f,
                                      2.f,
                                      ETeam::Enemy));
    simulation.AddCharacter(Character("Monster5",
                                      Vector2(),
                                      100,
                                      100,
                                      2.f,
                                      EDamageType::Physical,
                                      8.f,
                                      3.f,
                                      2.f,
                                      ETeam::Enemy));
    simulation.AddCharacter(Character("Monster6",
                                      Vector2(),
                                      0,
                                      100,
                                      6.f,
                                      EDamageType::Ice,
                                      3.f,
                                      3.f,
                                      2.f,
                                      ETeam::Enemy));

    simulation.PrintAll();

    const int32_t fps = 2;
    const float deltaTime = 1.f / static_cast<float>(fps);
    const int32_t totalFrame = 48;
    for (size_t ii = 0; ii < totalFrame; ++ii)
    {
        std::cout << "######################\n";
        simulation.Update(deltaTime);
        simulation.PrintAll();
        if (true == simulation.IsBattleFinished())
        {
            std::cout << "battle is finished.\n";
            break;
        }
    }

    simulation.PrintLogs();

    return 0;
}