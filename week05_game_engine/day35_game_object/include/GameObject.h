#pragma once

#include <string>
#include <vector>
#include <memory>
#include <utility>

#include "Component.h"

using ObjectID = int32_t;

class GameObject
{
public:
    GameObject(ObjectID id, const std::string &name);
    void Update(float deltaTime);

    void SetActive(bool isActive);
    bool IsActive() const;
    const std::string &GetName() const;
    ObjectID GetID() const;
    const std::vector<std::unique_ptr<Component>> &GetComponents() const;

    template <typename T, typename... Args>
    T *AddComponent(Args &&...args)
    {
        std::unique_ptr<T> component = std::make_unique<T>(std::forward<Args>(args)...);
        component->SetOwner(this);
        T *rawPtr = component.get();
        mComponents.push_back(std::move(component));

        return rawPtr;
    }

    template <typename T>
    void RemoveComponent()
    {
        std::vector<std::unique_ptr<Component>>::iterator iter = mComponents.begin();
        while (iter != mComponents.end())
        {
            T *casted = dynamic_cast<T *>(iter->get());
            if (nullptr != casted)
            {
                iter = mComponents.erase(iter);
                break;
            }
            else
            {
                iter++;
            }
        }
    }

    template <typename T>
    T *GetComponent()
    {
        for (const std::unique_ptr<Component> &componentPtr : mComponents)
        {
            T *casted = dynamic_cast<T *>(componentPtr.get());
            if (nullptr == casted)
            {
                continue;
            }

            return casted;
        }

        return nullptr;
    }

private:
    ObjectID mID;
    std::string mName;
    bool mIsActive = true;
    std::vector<std::unique_ptr<Component>> mComponents;
};
