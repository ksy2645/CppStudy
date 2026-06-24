#include "PanelElement.h"

PanelElement::PanelElement(UIElementID id, const std::string &name)
    : UIElement(id, name, EUIType::Panel)
{
}

PanelElement::PanelElement(UIElementID id, const std::string &name, const Vector2 &position, const Vector2 &size)
    : UIElement(id, name, EUIType::Panel, position, size)
{
}
