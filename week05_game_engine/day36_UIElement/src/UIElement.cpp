#include "UIElement.h"

#include <algorithm>
#include <iostream>

UIElement::UIElement(UIElementID id, const std::string &name, EUIType type)
    : mID(id), mName(name), mType(type)
{
}

UIElementID UIElement::GetUIID() const
{
    return mID;
}

const std::string &UIElement::GetName() const
{
    return mName;
}

UIElement *UIElement::GetParent() const
{
    return mParent;
}

const std::vector<std::unique_ptr<UIElement>> &UIElement::GetChildren() const
{
    return mChildren;
}

void UIElement::SetIsActive(bool isActive)
{
    mIsActive = isActive;
}

bool UIElement::GetIsActive() const
{
    return mIsActive;
}

UIElement *UIElement::FindUIElement(UIElementID id) const
{
    for (const std::unique_ptr<UIElement> &child : mChildren)
    {
        if (nullptr == child)
        {
            continue;
        }

        if (id == child->GetUIID())
        {
            return child.get();
        }

        if (UIElement *finded = child->FindUIElement(id))
        {
            return finded;
        }
    }
    return nullptr;
}

void UIElement::PrintTree(int32_t depth) const
{
    const char *indent = "  ";
    for (int32_t ii = 0; ii < depth; ++ii)
    {
        std::cout << indent;
    }

    if (false == mIsActive)
    {
        std::cout << "[Inactive] ";
    }
    // [type] name : main property value
    PrintStatus();

    depth++;
    for (const std::unique_ptr<UIElement> &child : mChildren)
    {
        if (nullptr == child)
        {
            continue;
        }

        child->PrintTree(depth);
    }
}

void UIElement::PrintStatus() const
{
    std::cout << "[" << ToString(mType) << "] " << mName << '\n';
}

void UIElement::AddChild(std::unique_ptr<UIElement> inChild)
{
    for (const std::unique_ptr<UIElement> &child : mChildren)
    {
        if (nullptr == child)
        {
            continue;
        }

        if (child == inChild)
        {
            return;
        }
    }

    inChild->mParent = this;
    mChildren.push_back(std::move(inChild));
}

bool UIElement::RemoveChild(UIElement *child)
{
    if (nullptr == child)
    {
        return false;
    }

    std::vector<std::unique_ptr<UIElement>>::const_iterator iter = mChildren.begin();
    while (iter != mChildren.end())
    {
        if (iter->get() != child)
        {
            iter++;
            continue;
        }

        iter = mChildren.erase(iter);
        return true;
    }

    return false;
}

bool UIElement::RemoveChildByID(UIElementID id)
{
    UIElement *finded = FindUIElement(id);
    if (nullptr == finded)
    {
        return false;
    }

    return RemoveChild(finded);
}

void UIElement::RemoveChildren()
{
    for (const std::unique_ptr<UIElement> &elementPtr : mChildren)
    {
        if (nullptr == elementPtr)
        {
            continue;
        }
        elementPtr->RemoveChildren();
        elementPtr->mChildren.clear();
    }
    mChildren.clear();
}

const char *ToString(EUIType type)
{
    switch (type)
    {
    case EUIType::None:
        return "None";
    case EUIType::Panel:
        return "Panel";
    case EUIType::Text:
        return "Text";
    case EUIType::Button:
        return "Button";
    default:
        return "Undefined";
    }
}

EUIType ToEnum(const std::string &type)
{
    if (type == "None")
    {
        return EUIType::None;
    }
    else if (type == "Panel")
    {
        return EUIType::Panel;
    }
    else if (type == "Text")
    {
        return EUIType::Text;
    }
    else if (type == "Button")
    {
        return EUIType::Button;
    }
    else
    {
        return EUIType::None;
    }
}
