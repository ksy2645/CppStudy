#pragma once

#include "UIElement.h"

#include <string>

class TextElement : public UIElement
{
public:
    TextElement(UIElementID id, const std::string &name);
    TextElement(UIElementID id, const std::string &name, const Vector2 &position, const Vector2 &size, const std::string &text = "");

    void SetText(const std::string &text);
    const std::string &GetText() const;

    void PrintStatus() const override;

private:
    std::string mText;
};