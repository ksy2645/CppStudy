#include "InventoryUIView.h"

#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"

bool InventoryUIView::Load(UILoader &uiLoader, UISystem &uiSystem, const std::string &filePath, UIElementID parentID)
{
    bool isSuccess = uiLoader.LoadFromFile(filePath, uiSystem, parentID);
    if (isSuccess)
    {
        mParentID = parentID;
        mFilePath = filePath;
    }

    mIsLoaded = isSuccess;
    return isSuccess;
}

bool InventoryUIView::Init(UISystem &uiSystem, UIElementID parentID)
{
    if (mIsInitialized)
    {
        return false;
    }

    mRootID = uiSystem.FindUIElementIDByNameInParent(parentID, "InventoryPanel");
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

    // if (TextElement *titleTextPtr = uiSystem.FindAs<TextElement>(mTitleTextID))
    // {
    //     titleTextPtr->SetText("Inventory");
    // }

    // if (ButtonElement *potionButtonPtr = uiSystem.FindAs<ButtonElement>(mUsePotionButtonID))
    // {
    //     potionButtonPtr->SetText("Use Potion");
    // }

    // if (ButtonElement *addPostionButtonPtr = uiSystem.FindAs<ButtonElement>(mAddPotionButtonID))
    // {
    //     addPostionButtonPtr->SetText("Add Potion");
    // }

    if (ButtonElement *closeButtonPtr = uiSystem.FindAs<ButtonElement>(mCloseButtonID))
    {
        // closeButtonPtr->SetText("Close");
        closeButtonPtr->SetIsActive(false);
    }

    mIsInitialized = true;
    return true;
}

bool InventoryUIView::Bind(UISystem &uiSystem)
{
    if (false == mIsInitialized || true == mIsBound)
    {
        return false;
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
    return true;
}

bool InventoryUIView::Refresh(UISystem &uiSystem)
{
    if (false == mIsInitialized || false == mIsDirty)
    {
        return false;
    }

    if (TextElement *potionCountTextPtr = uiSystem.FindAs<TextElement>(mPotionCountTextID))
    {
        potionCountTextPtr->SetText("Potion X" + std::to_string(mPotionCount));
    }

    mIsDirty = false;
    return true;
}

void InventoryUIView::Destroy(UISystem &uiSystem)
{
    if (false == uiSystem.RemoveUIElement(mRootID))
    {
        return;
    }

    ResetCached();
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

    (void)uiSystem.RemoveUIElement(mPotionCountTextID);
    potionButtonPtr->Click();
    rootPtr->PrintTree();

    // Destroy(uiSystem);
    // rootPtr->PrintTree();
}

void InventoryUIView::ResetCached()
{
    mRootID = InvalidUIElementID;
    mTitleTextID = InvalidUIElementID;
    mPotionCountTextID = InvalidUIElementID;
    mUsePotionButtonID = InvalidUIElementID;
    mAddPotionButtonID = InvalidUIElementID;
    mCloseButtonID = InvalidUIElementID;

    mIsLoaded = false;
    mIsInitialized = false;
    mIsBound = false;
    mIsDirty = true;
}

bool InventoryUIView::Reload(UILoader &uiLoader, UISystem &uiSystem)
{
    if (false == mIsLoaded)
    {
        return false;
    }

    if (false == uiLoader.PrepareFromFile(mFilePath))
    {
        return false;
    }

    if (false == uiSystem.RemoveUIElement(mRootID))
    {
        return false;
    }

    ResetCached();
    if (false == uiLoader.BuildUIFromDescs(uiSystem, mParentID))
    {
        return false;
    }

    if (false == Init(uiSystem, mParentID))
    {
        return false;
    }

    if (false == Bind(uiSystem))
    {
        return false;
    }

    if (false == Refresh(uiSystem))
    {
        return false;
    }
    mIsLoaded = true;

    return true;
}
