#include <iostream>

#include "UISystem.h"
#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"
#include "InventoryUIView.h"
#include "UILoader.h"

int main()
{
    UILoader uiLoader;

    UISystem uiSys;
    UIElement *rootPtr = uiSys.GetRoot();
    if (nullptr == rootPtr)
    {
        return 0;
    }

    InventoryUIView inventoryUI;
    inventoryUI.Load(uiLoader, uiSys, "../UI/InventoryPanel.txt", rootPtr->GetUIID());
    inventoryUI.Init(uiSys, rootPtr->GetUIID());
    inventoryUI.Bind(uiSys);
    inventoryUI.Refresh(uiSys);

    rootPtr->PrintTree();

    inventoryUI.Test(uiSys);

    // uiSys.RouteMouseClick(MouseEvent{Vector2(130.f, 130.f), EMouseButton::Left});
    // uiSys.RouteMouseClick(MouseEvent{Vector2(270.f, 130.f), EMouseButton::Left});
    // uiSys.RouteMouseClick(MouseEvent{Vector2(10.f, 10.f), EMouseButton::Left});

    inventoryUI.Reload(uiLoader, uiSys);

    // uiSys.RouteMouseClick(MouseEvent{Vector2(130.f, 130.f), EMouseButton::Left});
    // uiSys.RouteMouseClick(MouseEvent{Vector2(270.f, 130.f), EMouseButton::Left});
    // uiSys.RouteMouseClick(MouseEvent{Vector2(10.f, 10.f), EMouseButton::Left});

    inventoryUI.Test(uiSys);
    return 0;
}