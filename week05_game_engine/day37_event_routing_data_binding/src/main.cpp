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

    return 0;
}