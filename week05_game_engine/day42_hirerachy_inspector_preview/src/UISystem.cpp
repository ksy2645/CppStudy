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
    RegisterElement(mRoot.get());
}

bool UISystem::RouteMouseClick(const MouseEvent &mouseEvent)
{
    UIElement *hitElement = FindTopmostUIAtScreenPosition(mouseEvent.ScreenPosition);
    if (nullptr == hitElement)
    {
        std::cout << "Hit: None\n";
        return false;
    }

    std::cout << "Hit: " << hitElement->GetName() << '\n';
    ButtonElement *button = dynamic_cast<ButtonElement *>(hitElement);
    if (nullptr == button)
    {
        std::cout << "Not clickable element.\n";
        return false;
    }

    return button->Click();
}

UIElement *UISystem::FindTopmostUIAtScreenPosition(const Vector2 &screenPosition) const
{
    if (nullptr == mRoot)
    {
        return nullptr;
    }

    return FindTopmostUIAtScreenPosition(mRoot.get(), screenPosition);
}
UIElement *UISystem::FindTopmostUIAtScreenPosition(UIElement *element, const Vector2 &screenPosition) const
{
    // Control later by adding priority variables
    if (nullptr == element)
    {
        return nullptr;
    }

    if (false == element->GetIsActive())
    {
        return nullptr;
    }
    // also need to consider the case where the position is negative and it is outside the parentUI.
    // if (false == element->ContainPoint(screenPosition))
    // {
    //     return nullptr;
    // }

    const std::vector<std::unique_ptr<UIElement>> &rootChildren = element->mChildren;
    for (size_t ii = rootChildren.size(); 0 < ii; --ii)
    {
        size_t index = ii - 1;
        UIElement *rootChild = rootChildren[index].get();
        if (nullptr == rootChild)
        {
            continue;
        }

        UIElement *findedUI = FindTopmostUIAtScreenPosition(rootChild, screenPosition);
        if (nullptr == findedUI)
        {
            continue;
        }

        return findedUI;
    }

    if (element->ContainPoint(screenPosition))
    {
        return element;
    }

    return nullptr;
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
    const std::vector<UIElement *> &findedElements = FindUIElementByName(name);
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

UIElementID UISystem::FindUIElementIDByNameInParent(UIElementID parentID, const std::string &name) const
{
    const std::vector<UIElement *> &findedElements = FindUIElementByName(name);
    if (findedElements.empty())
    {
        return InvalidUIElementID;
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
            return element->GetUIID();
        }
    }

    return InvalidUIElementID;
}

bool UISystem::RemoveUIElement(UIElementID id)
{
    UIElement *uiElementPtr = FindUIElementByID(id);
    if (nullptr == uiElementPtr)
    {
        return false;
    }

    if (uiElementPtr == mRoot.get())
    {
        UnregisterElementSubTree(mRoot.get());
        mRoot.reset();
        return true;
    }

    UIElement *parent = uiElementPtr->GetParent();
    if (nullptr == parent)
    {
        return false;
    }

    UnregisterElementSubTree(uiElementPtr);
    if (false == parent->RemoveChild(uiElementPtr))
    {
        return false;
    }

    return true;
}

UIElement *UISystem::GetRoot() const
{
    return mRoot.get();
}

void UISystem::RegisterElement(UIElement *element)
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

void UISystem::UnregisterElement(UIElement *element)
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

void UISystem::UnregisterElementSubTree(UIElement *element)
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

        UnregisterElementSubTree(child.get());
    }

    UnregisterElement(element);
}

UIElementID UISystem::GenerateID()
{
    return mNextUIID++;
}
