#include "GameObject.h"

GameObject::GameObject(ObjectID id, const std::string &name)
    : mID(id), mName(name)
{
}

void GameObject::Update(float deltaTime)
{
    if (false == mIsActive)
    {
        return;
    }

    for (const std::unique_ptr<Component> &componentPtr : mComponents)
    {
        if (nullptr == componentPtr)
        {
            continue;
        }

        if (false == componentPtr->ShouldUpdateByGameObject())
        {
            continue;
        }

        componentPtr->Update(deltaTime);
    }
}

void GameObject::SetActive(bool isActive)
{
    mIsActive = isActive;
}

bool GameObject::IsActive() const
{
    return mIsActive;
}

const std::string &GameObject::GetName() const
{
    return mName;
}

ObjectID GameObject::GetID() const
{
    return mID;
}

const std::vector<std::unique_ptr<Component>> &GameObject::GetComponents() const
{
    return mComponents;
}
