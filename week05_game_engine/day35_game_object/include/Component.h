#pragma once

class GameObject;

class Component
{
public:
    virtual ~Component() = default;
    virtual void Update(float deltaTime) {}
    virtual bool ShouldUpdateByGameObject() const
    {
        return true;
    }

    void SetOwner(GameObject *owner);
    GameObject *GetOwner() const;

private:
    GameObject *mOwner = nullptr;
};