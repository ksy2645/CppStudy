#include <iostream>
#include <conio.h>

#include "UISystem.h"
#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"
#include "InventoryUIView.h"
#include "UILoader.h"

int main()
{
    UILoader uiLoader;

    UISystem uiSystem;
    UIElement *rootPtr = uiSystem.GetRoot();
    if (nullptr == rootPtr)
    {
        return 0;
    }

    InventoryUIView inventoryUI;
    inventoryUI.Load(uiSystem, uiLoader, "../UI/InventoryPanel.txt", rootPtr->GetUIID());

    // rootPtr->PrintTree();

    inventoryUI.Test(uiSystem);

    std::cout << "==================\n";
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(130.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(270.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(10.f, 10.f), EMouseButton::Left});

    (void)_getch();
    inventoryUI.Reload(uiSystem, uiLoader);

    // uiSystem.RouteMouseClick(MouseEvent{Vector2(130.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(270.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(10.f, 10.f), EMouseButton::Left});

    inventoryUI.Test(uiSystem);
    return 0;
}