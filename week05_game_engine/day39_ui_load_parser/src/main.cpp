#include <iostream>

#include "UISystem.h"
#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"
#include "InventoryUIView.h"
#include "UILoader.h"

int main()
{
    // const std::string InventoryPanelPath = "../UI/InventoryPanel.txt";
    const std::string InventoryPanelPath = "../UI/TestParsing.txt";
    UILoader uiLoader;

    UISystem uiSys;
    UIElement *rootPtr = uiSys.GetRoot();
    if (nullptr == rootPtr)
    {
        return 0;
    }
    uiLoader.LoadFromFile(InventoryPanelPath, uiSys, rootPtr->GetUIID());

    InventoryUIView inventoryUI;
    inventoryUI.Init(uiSys, rootPtr->GetUIID());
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