#pragma once

#include <vector>

class MovementComponent;

class MovementSystem
{
public:
    void Register(MovementComponent *component);
    void Unregister(MovementComponent *component);

    void Update(float deltaTime);

private:
    std::vector<MovementComponent *> mComponents;
};