#include "TextElement.h"

#include <iostream>
#include <iomanip>

TextElement::TextElement(UIElementID id, const std::string &name)
    : UIElement(id, name, EUIType::Text)
{
}

void TextElement::SetText(const std::string &text)
{
    mText = text;
}

const std::string &TextElement::GetText() const
{
    return mText;
}

void TextElement::PrintStatus() const
{
    std::cout << "[" << ToString(mType) << "] " << mName << " : " << std::quoted(mText) << '\n';
}
