#pragma once

#include <cstdint>
#include "UISystem.h"

class InventoryUIView
{
public:
    void Build(UISystem &uiSystem, UIElementID parentID);
    void Bind(UISystem &uiSystem);
    void Refresh(UISystem &uiSystem);
    void Destroy(UISystem &uiSystem);
    void Test(UISystem &uiSystem);

private:
    UIElementID mPanelID = 0;
    UIElementID mTitleTextID = 0;
    UIElementID mPotionCountTextID = 0;
    UIElementID mUsePotionButtonID = 0;
    UIElementID mAddPotionButtonID = 0;
    UIElementID mCloseButtonID = 0;

    bool mIsInitialized = false;
    bool mIsBound = false;
    bool mIsDirty = true;

    int32_t mPotionCount = 3;
};