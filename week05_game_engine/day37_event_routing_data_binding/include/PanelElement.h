#pragma once

#include "UIElement.h"

#include <string>

class PanelElement : public UIElement
{
public:
    PanelElement(UIElementID id, const std::string &name);
};