#include "InventoryUIView.h"

#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"

void InventoryUIView::Build(UISystem &uiSystem, UIElementID parentID)
{
    if (mIsInitialized)
    {
        return;
    }

    mPanelID = uiSystem.MakeUIElement<PanelElement>(parentID, "InventoryPanel", Vector2(100.f, 50.f), Vector2(300.f, 400.f));
    mTitleTextID = uiSystem.MakeUIElement<TextElement>(mPanelID, "TitleText", Vector2(130.f, 25.f), Vector2(140.f, 20.f));
    mPotionCountTextID = uiSystem.MakeUIElement<TextElement>(mPanelID, "PotionCountText", Vector2(20.f, 20.f), Vector2(160.f, 30.f));
    mUsePotionButtonID = uiSystem.MakeUIElement<ButtonElement>(mPanelID, "UsePotionButton", Vector2(20.f, 70.f), Vector2(120.f, 40.f));
    mAddPotionButtonID = uiSystem.MakeUIElement<ButtonElement>(mPanelID, "AddPotionButton", Vector2(160.f, 70.f), Vector2(120.f, 40.f));
    mCloseButtonID = uiSystem.MakeUIElement<ButtonElement>(mPanelID, "CloseButton", Vector2(300.f, 70.f), Vector2(120.f, 40.f));

    if (TextElement *titleTextPtr = uiSystem.FindAs<TextElement>(mTitleTextID))
    {
        titleTextPtr->SetText("Inventory");
    }

    if (ButtonElement *potionButtonPtr = uiSystem.FindAs<ButtonElement>(mUsePotionButtonID))
    {
        potionButtonPtr->SetText("Use Potion");
    }

    if (ButtonElement *addPostionButtonPtr = uiSystem.FindAs<ButtonElement>(mAddPotionButtonID))
    {
        addPostionButtonPtr->SetText("Add Potion");
    }

    if (ButtonElement *closeButtonPtr = uiSystem.FindAs<ButtonElement>(mCloseButtonID))
    {
        closeButtonPtr->SetText("Close");
        closeButtonPtr->SetIsActive(false);
    }

    mIsInitialized = true;
}

void InventoryUIView::Bind(UISystem &uiSystem)
{
    if (false == mIsInitialized || true == mIsBound)
    {
        return;
    }

    if (ButtonElement *potionButtonPtr = uiSystem.FindAs<ButtonElement>(mUsePotionButtonID))
    {
        potionButtonPtr->AddOnClick(
            [this, &uiSystem]()
            {
                if (0 == mPotionCount)
                {
                    std::cout << "Not Enough Potion.\n";
                    return;
                }
                std::cout << "Use Potion.\n";
                mPotionCount--;
                mIsDirty = true;
                Refresh(uiSystem);
            });
    }

    if (ButtonElement *addPostionButtonPtr = uiSystem.FindAs<ButtonElement>(mAddPotionButtonID))
    {
        addPostionButtonPtr->AddOnClick(
            [this, &uiSystem]()
            {
                std::cout << "Add Potion.\n";
                mPotionCount++;
                mIsDirty = true;
                Refresh(uiSystem);
            });
    }

    if (ButtonElement *closeButtonPtr = uiSystem.FindAs<ButtonElement>(mCloseButtonID))
    {
        closeButtonPtr->AddOnClick(
            []()
            {
                std::cout << "CloseButton Clicked.\n";
            });
    }

    mIsBound = true;
}

void InventoryUIView::Refresh(UISystem &uiSystem)
{
    if (false == mIsInitialized || false == mIsDirty)
    {
        return;
    }

    if (TextElement *potionCountTextPtr = uiSystem.FindAs<TextElement>(mPotionCountTextID))
    {
        potionCountTextPtr->SetText("Potion X" + std::to_string(mPotionCount));
    }

    mIsDirty = false;
}

void InventoryUIView::Destroy(UISystem &uiSystem)
{
    if (false == uiSystem.RemoveUIElement(mPanelID))
    {
        return;
    }

    mPanelID = 0;
    mTitleTextID = 0;
    mPotionCountTextID = 0;
    mUsePotionButtonID = 0;
    mAddPotionButtonID = 0;
    mCloseButtonID = 0;

    mIsInitialized = false;
    mIsBound = false;
    mIsDirty = true;
}

void InventoryUIView::Test(UISystem &uiSystem)
{
    if (false == mIsInitialized)
    {
        return;
    }
    ButtonElement *potionButtonPtr = uiSystem.FindAs<ButtonElement>(mUsePotionButtonID);
    if (nullptr == potionButtonPtr)
    {
        return;
    }

    ButtonElement *addPostionButtonPtr = uiSystem.FindAs<ButtonElement>(mAddPotionButtonID);
    if (nullptr == addPostionButtonPtr)
    {
        return;
    }

    ButtonElement *closeButtonPtr = uiSystem.FindAs<ButtonElement>(mCloseButtonID);
    if (nullptr == closeButtonPtr)
    {
        return;
    }

    UIElement *rootPtr = uiSystem.GetRoot();

    potionButtonPtr->Click();
    closeButtonPtr->Click();
    rootPtr->PrintTree();

    addPostionButtonPtr->Click();
    rootPtr->PrintTree();

    uiSystem.RemoveUIElement(mPotionCountTextID);
    potionButtonPtr->Click();
    rootPtr->PrintTree();

    // Destroy(uiSystem);
    // rootPtr->PrintTree();
}
