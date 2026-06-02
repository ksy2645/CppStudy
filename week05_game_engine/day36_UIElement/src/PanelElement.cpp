#include "PanelElement.h"

PanelElement::PanelElement(UIElementID id, const std::string &name)
    : UIElement(id, name, EUIType::Panel)
{
}