#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <unordered_map>

#include "UIElement.h"

class UISystem
{
public:
    static std::unique_ptr<UIElement> Create(UIElementID id, const std::string &name, const std::string &type);

public:
    UISystem();

    template <typename T, typename... Args>
    UIElementID MakeUIElement(UIElementID parentId, const std::string &name, Args &&...args)
    {
        if (nullptr == mRoot)
        {
            return 0;
        }

        UIElement *parentElementPtr = nullptr;
        if (parentId == mRoot->GetUIID())
        {
            parentElementPtr = mRoot.get();
        }
        else
        {
            parentElementPtr = FindUIElement(parentId);
        }

        if (nullptr == parentElementPtr)
        {
            return 0;
        }

        std::unique_ptr<T> uiElement = std::make_unique<T>(GenerateID(), name, std::forward<Args>(args)...);
        UIElement *rawPtr = uiElement.get();
        parentElementPtr->AddChild(std::move(uiElement));

        RegistElement(rawPtr);
        return rawPtr->GetUIID();
    }

    UIElement *FindUIElement(UIElementID id) const;
    void RemoveUIElement(UIElementID id);

    UIElement *GetRoot() const;

private:
    void CreateRoot();
    void RegistElement(UIElement *element);
    void UnregistElement(UIElement *element);
    void UnregistElementSubTree(UIElement *element);
    UIElementID GenerateID();

private:
    UIElementID mNextUIID = 1;
    std::unique_ptr<UIElement> mRoot;

    std::unordered_map<UIElementID, UIElement *> mElementsByID;
};