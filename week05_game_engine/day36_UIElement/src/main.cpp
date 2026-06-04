#include <iostream>

#include "UISystem.h"
#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"

int main()
{
    UISystem uiSys;
    UIElement *rootPtr = uiSys.GetRoot();
    if (nullptr == rootPtr)
    {
        return 0;
    }

    UIElementID inventoryPanelID = uiSys.MakeUIElement<PanelElement>(rootPtr->GetUIID(), "InventoryPanel");

    UIElementID titleTextID = uiSys.MakeUIElement<TextElement>(inventoryPanelID, "TitleText");
    UIElementID potionButtonID = uiSys.MakeUIElement<ButtonElement>(inventoryPanelID, "PotionButton");
    UIElementID closeButtonID = uiSys.MakeUIElement<ButtonElement>(inventoryPanelID, "CloseButton");

    if (TextElement *titleTextPtr = dynamic_cast<TextElement *>(uiSys.FindUIElement(titleTextID)))
    {
        titleTextPtr->SetText("Inventory");
    }

    if (ButtonElement *potionButtonPtr = dynamic_cast<ButtonElement *>(uiSys.FindUIElement(potionButtonID)))
    {
        potionButtonPtr->SetText("Use Potion");
        potionButtonPtr->AddOnClick(
            []()
            {
                std::cout << "PotionButton Clicked.\n";
            });
    }

    if (ButtonElement *closeButtonPtr = dynamic_cast<ButtonElement *>(uiSys.FindUIElement(closeButtonID)))
    {
        closeButtonPtr->SetText("Close");
        closeButtonPtr->AddOnClick(
            []()
            {
                std::cout << "CloseButton Clicked.\n";
            });
        closeButtonPtr->SetIsActive(false);
    }

    rootPtr->PrintTree();

    if (ButtonElement *potionButtonPtr = dynamic_cast<ButtonElement *>(uiSys.FindUIElement(potionButtonID)))
    {
        potionButtonPtr->Click();
    }

    if (ButtonElement *closeButtonPtr = dynamic_cast<ButtonElement *>(uiSys.FindUIElement(closeButtonID)))
    {
        closeButtonPtr->Click();
    }

    uiSys.RemoveUIElement(inventoryPanelID);

    rootPtr->PrintTree();
    return 0;
}