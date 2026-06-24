#include "TextElement.h"

#include <iostream>
#include <iomanip>

TextElement::TextElement(UIElementID id, const std::string &name)
    : UIElement(id, name, EUIType::Text)
{
}

TextElement::TextElement(UIElementID id, const std::string &name, const Vector2 &position, const Vector2 &size, const std::string &text)
    : UIElement(id, name, EUIType::Text, position, size), mText(text)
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
