#include "InventoryUIView.h"

#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"

void InventoryUIView::Test(UISystem &uiSystem)
{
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
    Update(uiSystem);
    rootPtr->PrintTree();

    addPostionButtonPtr->Click();
    Update(uiSystem);
    rootPtr->PrintTree();

    (void)uiSystem.RemoveUIElement(mPotionCountTextID);
    potionButtonPtr->Click();
    Update(uiSystem);
    rootPtr->PrintTree();

    // Destroy(uiSystem);
    // rootPtr->PrintTree();
}

bool InventoryUIView::CacheElements(UISystem &uiSystem)
{
    mTitleTextID = uiSystem.FindUIElementIDByNameInParent(mRootID, "TitleText");
    mPotionCountTextID = uiSystem.FindUIElementIDByNameInParent(mRootID, "PotionCountText");
    mUsePotionButtonID = uiSystem.FindUIElementIDByNameInParent(mRootID, "UsePotionButton");
    mAddPotionButtonID = uiSystem.FindUIElementIDByNameInParent(mRootID, "AddPotionButton");
    mCloseButtonID = uiSystem.FindUIElementIDByNameInParent(mRootID, "CloseButton");

    if (InvalidUIElementID == mRootID ||
        InvalidUIElementID == mTitleTextID ||
        InvalidUIElementID == mPotionCountTextID ||
        InvalidUIElementID == mUsePotionButtonID ||
        InvalidUIElementID == mAddPotionButtonID ||
        InvalidUIElementID == mCloseButtonID)
    {
        return false;
    }

    return true;
}

bool InventoryUIView::InitializeElements(UISystem &uiSystem)
{
    if (ButtonElement *closeButtonPtr = uiSystem.FindAs<ButtonElement>(mCloseButtonID))
    {
        // closeButtonPtr->SetText("Close");
        closeButtonPtr->SetIsActive(false);
    }

    return true;
}

bool InventoryUIView::BindEvents(UISystem &uiSystem)
{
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
                MarkDirty();
            });
    }

    if (ButtonElement *addPostionButtonPtr = uiSystem.FindAs<ButtonElement>(mAddPotionButtonID))
    {
        addPostionButtonPtr->AddOnClick(
            [this, &uiSystem]()
            {
                std::cout << "Add Potion.\n";
                mPotionCount++;
                MarkDirty();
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

    return true;
}

bool InventoryUIView::RefreshView(UISystem &uiSystem)
{
    if (TextElement *potionCountTextPtr = uiSystem.FindAs<TextElement>(mPotionCountTextID))
    {
        potionCountTextPtr->SetText("Potion X" + std::to_string(mPotionCount));
    }

    return true;
}

void InventoryUIView::ResetElementsCached()
{
    mTitleTextID = InvalidUIElementID;
    mPotionCountTextID = InvalidUIElementID;
    mUsePotionButtonID = InvalidUIElementID;
    mAddPotionButtonID = InvalidUIElementID;
    mCloseButtonID = InvalidUIElementID;
}
