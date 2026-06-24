#pragma once

#include <string>
#include "UISystem.h"
#include "UILoader.h"

enum class EUIViewState
{
    Unloaded,

    TreeBuilt,
    ElementsCached,
    Initialized,
    Bound,

    Ready,

    Count
};

struct UIViewSource
{
    UIElementID ParentID = InvalidUIElementID;
    std::string Path;
};

class UIView
{
public:
    bool Load(UISystem &uiSystem, UILoader &uiLoader, const std::string &filePath, UIElementID parentID);
    bool Reload(UISystem &uiSystem, UILoader &uiLoader);
    bool BuildPreparedView(UISystem &uiSystem, UILoader &uiLoader);
    bool Unload(UISystem &uiSystem);
    void Update(UISystem &uiSystem);
    void ResetRuntimeState();

    virtual bool CacheElements(UISystem &uiSystem) = 0;
    virtual bool InitializeElements(UISystem &uiSystem) = 0;
    virtual bool BindEvents(UISystem &uiSystem) = 0;
    virtual bool RefreshView(UISystem &uiSystem) = 0;
    virtual void ResetElementsCached() = 0;

    UIElementID GetRootID() const;

protected:
    void MarkDirty();

protected:
    UIViewSource mSource;
    UIElementID mRootID = InvalidUIElementID;
    EUIViewState mState = EUIViewState::Unloaded;
    bool mIsDirty = true;
};