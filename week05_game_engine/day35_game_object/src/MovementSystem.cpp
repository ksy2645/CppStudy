#include "MovementSystem.h"

#include <cstdint>
#include "MovementComponent.h"

void MovementSystem::Register(MovementComponent *component)
{
    if (nullptr == component)
    {
        return;
    }

    for (MovementComponent *registered : mComponents)
    {
        if (component == registered)
        {
            return;
        }
    }

    mComponents.push_back(component);
}

void MovementSystem::Unregister(MovementComponent *component)
{
    for (size_t ii = 0; ii < mComponents.size(); ++ii)
    {
        const MovementComponent *componentPtr = mComponents[ii];
        if (componentPtr == component)
        {
            mComponents.erase(mComponents.begin() + ii);
            return;
        }
    }
}

void MovementSystem::Update(float deltaTime)
{
    for (MovementComponent *componentPtr : mComponents)
    {
        if (nullptr != componentPtr)
        {
            componentPtr->Update(deltaTime);
        }
    }
}
