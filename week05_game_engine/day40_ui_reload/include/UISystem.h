#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <unordered_map>

#include "UIElement.h"
#include "UIInputEvent.h"

const static UIElementID InvalidUIElementID = 0;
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
            return InvalidUIElementID;
        }

        UIElement *parentElementPtr = nullptr;
        if (parentId == mRoot->GetUIID())
        {
            parentElementPtr = mRoot.get();
        }
        else
        {
            parentElementPtr = FindUIElementByID(parentId);
        }

        if (nullptr == parentElementPtr)
        {
            return InvalidUIElementID;
        }

        if (InvalidUIElementID != FindUIElementIDByNameInParent(parentId, name))
        {
            return InvalidUIElementID;
        }

        std::unique_ptr<T> uiElement = std::make_unique<T>(GenerateID(), name, std::forward<Args>(args)...);
        UIElement *rawPtr = uiElement.get();
        parentElementPtr->AddChild(std::move(uiElement));

        RegisterElement(rawPtr);
        return rawPtr->GetUIID();
    }

    template <typename T>
    T *FindAs(UIElementID id)
    {
        UIElement *element = FindUIElementByID(id);
        if (nullptr == element)
        {
            return nullptr;
        }

        return dynamic_cast<T *>(element);
    }

    bool RouteMouseClick(const MouseEvent &mouseEvent);
    UIElement *FindTopmostUIAtScreenPosition(const Vector2 &screenPosition) const;
    UIElement *FindTopmostUIAtScreenPosition(UIElement *element, const Vector2 &screenPosition) const;
    UIElement *FindUIElementByID(UIElementID id) const;
    const std::vector<UIElement *> &FindUIElementByName(const std::string &name) const;
    UIElement *FindUIElementByNameInParent(UIElementID parentID, const std::string &name) const;
    UIElementID FindUIElementIDByNameInParent(UIElementID parentID, const std::string &name) const;
    bool RemoveUIElement(UIElementID id);

    UIElement *GetRoot() const;

private:
    void CreateRoot();
    void RegisterElement(UIElement *element);
    void UnregisterElement(UIElement *element);
    void UnregisterElementSubTree(UIElement *element);
    UIElementID GenerateID();

private:
    UIElementID mNextUIID = 1;
    std::unique_ptr<UIElement> mRoot;

    std::unordered_map<UIElementID, UIElement *> mElementsByID;
    std::unordered_map<std::string, std::vector<UIElement *>> mElementsByName;
};