#pragma once

#include "UIElement.h"

#include <functional>
#include <vector>
#include <cstdint>

class ButtonElement : public UIElement
{
public:
    using ClickCallback = std::function<void()>;

public:
    ButtonElement(UIElementID id, const std::string &name);
    ButtonElement(UIElementID id, const std::string &name, const Vector2 &position, const Vector2 &size, const std::string &text = "");

    bool Click();

    size_t AddOnClick(const ClickCallback &callBack);
    void RemoveOnClick(size_t handle);

    void SetText(const std::string &text);
    const std::string &GetText() const;

    void PrintStatus() const override;

private:
    void NotifyOnClick();

private:
    std::vector<ClickCallback> mOnClickCallbacks;
    std::string mText;
};