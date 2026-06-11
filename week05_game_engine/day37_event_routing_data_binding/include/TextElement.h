#pragma once

#include "UIElement.h"

#include <string>

class TextElement : public UIElement
{
public:
    TextElement(UIElementID id, const std::string &name);

    void SetText(const std::string &text);
    const std::string &GetText() const;

    void PrintStatus() const override;

private:
    std::string mText;
};