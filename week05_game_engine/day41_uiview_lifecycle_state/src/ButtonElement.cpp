#include "ButtonElement.h"

#include <iostream>
#include <iomanip>

ButtonElement::ButtonElement(UIElementID id, const std::string &name)
    : UIElement(id, name, EUIType::Button)
{
}

ButtonElement::ButtonElement(UIElementID id, const std::string &name, const Vector2 &position, const Vector2 &size, const std::string &text)
    : UIElement(id, name, EUIType::Button, position, size), mText(text)
{
}

size_t ButtonElement::AddOnClick(const ClickCallback &callBack)
{
    mOnClickCallbacks.push_back(callBack);
    return mOnClickCallbacks.size() - 1;
}

void ButtonElement::RemoveOnClick(size_t handle)
{
    if (mOnClickCallbacks.size() <= handle)
    {
        return;
    }
    mOnClickCallbacks[handle] = nullptr;
}

void ButtonElement::SetText(const std::string &text)
{
    mText = text;
}

const std::string &ButtonElement::GetText() const
{
    return mText;
}

void ButtonElement::PrintStatus() const
{
    std::cout << "[" << ToString(mType) << "] " << mName << " : " << std::quoted(mText) << '\n';
}

bool ButtonElement::Click()
{
    if (false == mIsActive)
    {
        return false;
    }

    NotifyOnClick();

    return true;
}

void ButtonElement::NotifyOnClick()
{
    for (const ClickCallback &callback : mOnClickCallbacks)
    {
        if (nullptr != callback)
        {
            callback();
        }
    }
}
