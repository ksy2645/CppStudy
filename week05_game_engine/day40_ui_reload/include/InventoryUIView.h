#pragma once

#include <cstdint>
#include "UISystem.h"
#include "UILoader.h"

struct UIViewSource
{
    std::string Path;
    UIElementID ParentID;
};

class InventoryUIView
{
public:
    bool Load(UILoader &uiLoader, UISystem &uiSystem, const std::string &filePath, UIElementID parentID);
    bool Init(UISystem &uiSystem, UIElementID parentID);
    bool Bind(UISystem &uiSystem);
    bool Refresh(UISystem &uiSystem);
    void Destroy(UISystem &uiSystem);
    void Test(UISystem &uiSystem);
    void ResetCached();

    bool Reload(UILoader &uiLoader, UISystem &uiSys);

private:
    std::string mFilePath = "../UI/TestParsing.txt";
    UIElementID mParentID = 0;

    UIElementID mRootID = 0;
    UIElementID mTitleTextID = 0;
    UIElementID mPotionCountTextID = 0;
    UIElementID mUsePotionButtonID = 0;
    UIElementID mAddPotionButtonID = 0;
    UIElementID mCloseButtonID = 0;

    bool mIsLoaded = false;
    bool mIsInitialized = false;
    bool mIsBound = false;
    bool mIsDirty = true;

    int32_t mPotionCount = 3;
};