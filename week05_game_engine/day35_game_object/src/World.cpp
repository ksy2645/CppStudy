#include "World.h"

#include <iostream>

#include "MovementComponent.h"

ObjectID World::CreateObject(const std::string &name)
{
    mNextObjectID++;
    std::unique_ptr<GameObject> objectPtr = std::make_unique<GameObject>(mNextObjectID, name);
    mGameObjects.push_back(std::move(objectPtr));
    return mNextObjectID;
}

void World::Update(float deltaTime)
{
    if (deltaTime <= 0)
    {
        return;
    }

    for (const std::unique_ptr<GameObject> &gameObject : mGameObjects)
    {
        if (nullptr == gameObject)
        {
            continue;
        }

        gameObject->Update(deltaTime);
    }

    mMovementSystem.Update(deltaTime);

    // last
    FlushDestroyObjects();
}

void World::PrintObjects() const
{
    std::cout << "===== GameObject List =====\n";
    for (const std::unique_ptr<GameObject> &gameObject : mGameObjects)
    {
        if (nullptr == gameObject)
        {
            continue;
        }

        std::cout << gameObject->GetName() << '\n';
    }
}

MovementSystem &World::GetMovementSystem()
{
    return mMovementSystem;
}

void World::RegisterComponent(Component *component)
{
    if (MovementComponent *movement = dynamic_cast<MovementComponent *>(component))
    {
        mMovementSystem.Register(movement);
    }
}

void World::UnregisterComponent(Component *component)
{
    if (MovementComponent *movement = dynamic_cast<MovementComponent *>(component))
    {
        mMovementSystem.Unregister(movement);
    }
}

GameObject *World::FindObject(ObjectID id) const
{
    for (const std::unique_ptr<GameObject> &object : mGameObjects)
    {
        if (nullptr == object)
        {
            continue;
        }

        if (object->GetID() == id)
        {
            return object.get();
        }
    }
    return nullptr;
}

void World::RequestDestroyObject(ObjectID id)
{
    mPendingDestroyObjects.push_back(id);
}

void World::FlushDestroyObjects()
{
    for (ObjectID id : mPendingDestroyObjects)
    {
        DestroyObject(id);
    }

    mPendingDestroyObjects.clear();
}

void World::DestroyObject(ObjectID id)
{
    for (std::vector<std::unique_ptr<GameObject>>::const_iterator iter = mGameObjects.begin(); iter != mGameObjects.end(); ++iter)
    {
        GameObject *object = iter->get();
        if (nullptr == object)
        {
            continue;
        }

        if (id != object->GetID())
        {
            continue;
        }

        for (const std::unique_ptr<Component> &componentPtr : object->GetComponents())
        {
            UnregisterComponent(componentPtr.get());
        }

        mGameObjects.erase(iter);
        return;
    }
}
