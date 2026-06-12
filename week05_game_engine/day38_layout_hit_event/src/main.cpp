#include <iostream>

#include "UISystem.h"
#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"
#include "InventoryUIView.h"

int main()
{
    UISystem uiSys;
    UIElement *rootPtr = uiSys.GetRoot();
    if (nullptr == rootPtr)
    {
        return 0;
    }

    InventoryUIView inventoryUI;
    inventoryUI.Build(uiSys, rootPtr->GetUIID());
    inventoryUI.Bind(uiSys);
    inventoryUI.Refresh(uiSys);

    rootPtr->PrintTree();

    inventoryUI.Test(uiSys);

    uiSys.RouteMouseClick(MouseEvent{Vector2(130.f, 130.f), EMouseButton::Left});
    uiSys.RouteMouseClick(MouseEvent{Vector2(270.f, 130.f), EMouseButton::Left});
    uiSys.RouteMouseClick(MouseEvent{Vector2(10.f, 10.f), EMouseButton::Left});

    rootPtr->PrintTree();
    return 0;
}