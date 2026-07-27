#pragma once

#include <cstdint>
#include "UIView.h"

class InventoryUIView : public UIView
{
public:
    void Test(UISystem &uiSystem);

    bool CacheElements(UISystem &uiSystem) override;
    bool InitializeElements(UISystem &uiSystem) override;
    bool BindEvents(UISystem &uiSystem) override;
    bool RefreshView(UISystem &uiSystem) override;
    void ResetElementsCached() override;

private:
    std::string mFilePath = "../UI/TestParsing.txt";
    UIElementID mParentID = 0;

    UIElementID mTitleTextID = 0;
    UIElementID mPotionCountTextID = 0;
    UIElementID mUsePotionButtonID = 0;
    UIElementID mAddPotionButtonID = 0;
    UIElementID mCloseButtonID = 0;

    int32_t mPotionCount = 3;
};