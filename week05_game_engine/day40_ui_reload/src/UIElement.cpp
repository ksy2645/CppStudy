#include "UIElement.h"

#include <algorithm>
#include <iostream>

UIElement::UIElement(UIElementID id,
                     const std::string &name,
                     EUIType type,
                     const Vector2 &position,
                     const Vector2 &size)
    : mID(id), mName(name), mType(type), mLocalRect(position, size)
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

EUIType UIElement::GetType() const
{
    return mType;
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

void UIElement::SetLocalPosition(const Vector2 &position)
{
    mLocalRect.Position = position;
}

void UIElement::SetSize(const Vector2 &size)
{
    mLocalRect.SetSize(size);
}

Vector2 UIElement::GetWorldPosition() const
{
    if (nullptr == mParent)
    {
        return mLocalRect.Position;
    }

    return mParent->GetWorldPosition() + mLocalRect.Position;
}

bool UIElement::ContainPoint(const Vector2 &point) const
{
    const Vector2 minPoint = GetWorldPosition();
    const Vector2 maxPoint = minPoint + mLocalRect.Size;
    if (point.X < minPoint.X || maxPoint.X < point.X)
    {
        return false;
    }

    if (point.Y < minPoint.Y || maxPoint.Y < point.Y)
    {
        return false;
    }

    return true;
}

void UIElement::PrintTree(int32_t depth) const
{
    const char *indent = "  ";
    std::string preFix = "";
    for (int32_t ii = 0; ii < depth; ++ii)
    {
        preFix += indent;
    }

    std::cout << preFix;
    if (false == mIsActive)
    {
        std::cout << "[Inactive] ";
    }
    // [type] name : main property value
    PrintStatus();

    std::cout << preFix << "position = " << mLocalRect.Position.GetStatus() << '\n';
    std::cout << preFix << "size = " << mLocalRect.Size.GetStatus() << '\n';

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
    if (nullptr == inChild)
    {
        return;
    }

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

Rect::Rect(const Vector2 &pos, const Vector2 &size)
    : Position(pos), Size(size)
{
    if (Size.X <= 0.f)
    {
        Size.X = 0.f;
    }

    if (Size.Y <= 0.f)
    {
        Size.Y = 0.f;
    }
}

void Rect::SetSize(const Vector2 &size)
{
    Size = size;
    if (Size.X <= 0.f)
    {
        Size.X = 0.f;
    }

    if (Size.Y <= 0.f)
    {
        Size.Y = 0.f;
    }
}
