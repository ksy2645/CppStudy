#include <iostream>
#include <vector>

#include "PlayerMover.h"

void TestMoveSimulate(PlayerMover &playerMover, const InputState &inputState, float &curTimeOut, int &curFrameOut, const int frame)
{

    std::cout << "##### TestMoveSimulate #####\n";

    const int fps = 30;
    float deltaTime = 1.f / static_cast<float>(fps);
    playerMover.PrintStatus();
    for (int ii = 0; ii < frame; ++ii)
    {
        curTimeOut += deltaTime;
        curFrameOut++;
        std::cout << "curTime: " << curTimeOut << ", curFrame: " << curFrameOut << '\n';
        playerMover.Update(inputState, deltaTime);
        playerMover.PrintStatus();
    }
}

int main()
{
    PlayerMover playerMover(Vector2(0.f, 0.f), 5.f);
    float curTime = 0.f;
    int curFrame = 0;
    InputState inputUp;
    inputUp.bUp = true;
    InputState inputDown;
    inputDown.bDown = true;
    InputState inputUpDown;
    inputUpDown.bUp = true;
    inputUpDown.bDown = true;
    InputState inputRight;
    inputRight.bRight = true;
    InputState inputLeft;
    inputLeft.bLeft = true;
    InputState inputRightLeft;
    inputRightLeft.bRight = true;
    inputRightLeft.bLeft = true;

    TestMoveSimulate(playerMover, inputUp, curTime, curFrame, 5);
    std::cout << "\n";
    TestMoveSimulate(playerMover, inputDown, curTime, curFrame, 5);
    std::cout << "\n";
    TestMoveSimulate(playerMover, inputUpDown, curTime, curFrame, 5);
    std::cout << "\n";
    TestMoveSimulate(playerMover, inputRight, curTime, curFrame, 5);
    std::cout << "\n";
    TestMoveSimulate(playerMover, inputLeft, curTime, curFrame, 5);
    std::cout << "\n";
    TestMoveSimulate(playerMover, inputRightLeft, curTime, curFrame, 5);
    return 0;
}