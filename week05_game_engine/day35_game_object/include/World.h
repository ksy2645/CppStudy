#pragma once

#include <vector>
#include <memory>
#include <utility>

#include "GameObject.h"
#include "MovementSystem.h"

class World
{
public:
    ObjectID CreateObject(const std::string &name);

    void Update(float deltaTime);
    void PrintObjects() const;

    MovementSystem &GetMovementSystem();

    void RegisterComponent(Component *component);
    void UnregisterComponent(Component *component);

    GameObject *FindObject(ObjectID id) const;

    void RequestDestroyObject(ObjectID id);

    template <typename T, typename... Args>
    T *AddComponent(ObjectID id, Args &&...args)
    {
        GameObject *objectptr = FindObject(id);
        if (nullptr == objectptr)
        {
            return nullptr;
        }

        T *component = objectptr->AddComponent<T>(std::forward<Args>(args)...);

        RegisterComponent(component);

        return component;
    }

    template <typename T>
    void RemoveComponent(GameObject *object)
    {
        if (nullptr == object)
        {
            return;
        }

        T *componentPtr = object->GetComponent<T>();
        if (nullptr == componentPtr)
        {
            return;
        }

        UnregisterComponent(componentPtr);
        object->RemoveComponent<T>();
    }

private:
    void FlushDestroyObjects();
    void DestroyObject(ObjectID id);

private:
    std::vector<std::unique_ptr<GameObject>> mGameObjects;
    std::vector<ObjectID> mPendingDestroyObjects;
    MovementSystem mMovementSystem;
    ObjectID mNextObjectID = 0;
};