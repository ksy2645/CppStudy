#include "UISystem.h"

#include <algorithm>

#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"

std::unique_ptr<UIElement> UISystem::Create(UIElementID id, const std::string &name, const std::string &type)
{
    if (type == "Panel")
    {
        return std::make_unique<PanelElement>(id, name);
    }

    if (type == "Text")
    {
        return std::make_unique<TextElement>(id, name);
    }

    if (type == "Button")
    {
        return std::make_unique<ButtonElement>(id, name);
    }

    return nullptr;
}

UISystem::UISystem()
{
    CreateRoot();
}

void UISystem::CreateRoot()
{
    mRoot = std::make_unique<PanelElement>(GenerateID(), "Root");
    RegistElement(mRoot.get());
}

UIElement *UISystem::FindUIElement(UIElementID id) const
{
    for (UIElement *uielementPtr : mUIElements)
    {
        if (nullptr == uielementPtr)
        {
            continue;
        }

        if (uielementPtr->GetUIID() == id)
        {
            return uielementPtr;
        }
    }

    return nullptr;
}

void UISystem::RemoveUIElement(UIElementID id)
{
    UIElement *uiElementPtr = FindUIElement(id);
    if (nullptr == uiElementPtr)
    {
        return;
    }

    if (uiElementPtr == mRoot.get())
    {
        UnregistElementSubTree(mRoot.get());
        mRoot.reset();
        return;
    }

    UIElement *parent = uiElementPtr->GetParent();
    if (nullptr == parent)
    {
        return;
    }

    UnregistElementSubTree(uiElementPtr);
    parent->RemoveChild(uiElementPtr);
}

UIElement *UISystem::GetRoot() const
{
    return mRoot.get();
}

void UISystem::RegistElement(UIElement *element)
{
    if (nullptr == element)
    {
        return;
    }

    if (nullptr != FindUIElement(element->GetUIID()))
    {
        return;
    }
    mUIElements.push_back(element);
}

void UISystem::UnregistElement(UIElement *element)
{
    auto findedIter = std::find(mUIElements.begin(), mUIElements.end(), element);
    if (findedIter != mUIElements.end())
    {
        mUIElements.erase(findedIter);
    }

    // std::vector<UIElement *>::const_iterator iter = mUIElements.begin();
    // while (iter != mUIElements.end())
    // {
    //     if ((*iter) == element)
    //     {
    //         mUIElements.erase(iter);
    //         break;
    //     }
    //     iter++;
    // }
}

void UISystem::UnregistElementSubTree(UIElement *element)
{
    if (nullptr == element)
    {
        return;
    }

    const std::vector<std::unique_ptr<UIElement>> &children = element->GetChildren();
    for (const std::unique_ptr<UIElement> &child : children)
    {
        if (nullptr == child)
        {
            continue;
        }

        UnregistElementSubTree(child.get());
    }

    UnregistElement(element);
}

UIElementID UISystem::GenerateID()
{
    return mNextUIID++;
}
