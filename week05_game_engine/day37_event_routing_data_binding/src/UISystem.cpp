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

UIElement *UISystem::FindUIElementByID(UIElementID id) const
{
    std::unordered_map<UIElementID, UIElement *>::const_iterator iter = mElementsByID.find(id);
    if (iter != mElementsByID.end())
    {
        return iter->second;
    }

    return nullptr;
}

const std::vector<UIElement *> &UISystem::FindUIElementByName(const std::string &name) const
{
    static const std::vector<UIElement *> empty;
    auto iterByName = mElementsByName.find(name);
    if (iterByName == mElementsByName.end())
    {
        return empty;
    }

    return iterByName->second;
}

UIElement *UISystem::FindUIElementByNameInParent(UIElementID parentID, const std::string &name) const
{
    const std::vector<UIElement *> findedElements = FindUIElementByName(name);
    if (findedElements.empty())
    {
        return nullptr;
    }

    for (UIElement *element : findedElements)
    {
        if (nullptr == element)
        {
            continue;
        }

        UIElement *parent = element->GetParent();
        if (nullptr == parent)
        {
            continue;
        }

        if (parentID == parent->GetUIID())
        {
            return element;
        }
    }

    return nullptr;
}

void UISystem::RemoveUIElement(UIElementID id)
{
    UIElement *uiElementPtr = FindUIElementByID(id);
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

    {
        // mElementsByID.emplace(element->GetUIID(), element);
        // mElementsByID[element->GetUIID()] = element;
        // if (mElementsByID.end() == mElementsByID.find(element->GetUIID()))
        // {
        //     mElementsByID[element->GetUIID()] = element;
        // }
        // auto [iter, inserted] = mElementsByID.emplace(element->GetUIID(), element);
        auto result = mElementsByID.emplace(element->GetUIID(), element);
        if (false == result.second)
        {
            return;
        }
    }

    {
        std::vector<UIElement *> &vec = mElementsByName[element->GetName()];
        auto findedIter = std::find(vec.begin(), vec.end(), element);
        if (findedIter == vec.end())
        {
            vec.push_back(element);
        }
    }
}

void UISystem::UnregistElement(UIElement *element)
{
    if (nullptr == element)
    {
        return;
    }

    mElementsByID.erase(element->GetUIID());

    {
        auto iterByName = mElementsByName.find(element->GetName());
        if (iterByName != mElementsByName.end())
        {
            std::vector<UIElement *> &vec = iterByName->second;
            // auto iterFinded = std::find(vec.begin(), vec.end(), element);
            // if (iterFinded != vec.end())
            // {
            //     vec.erase(iterFinded);
            // }
            vec.erase(std::remove(vec.begin(), vec.end(), element), vec.end());
            if (vec.empty())
            {
                mElementsByName.erase(iterByName);
            }
        }
    }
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
