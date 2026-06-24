#include "UIView.h"

bool UIView::Load(UISystem &uiSystem, UILoader &uiLoader, const std::string &filePath, UIElementID parentID)
{
    if (mState != EUIViewState::Unloaded)
    {
        return false;
    }

    if (false == uiLoader.PrepareFromFile(filePath))
    {
        return false;
    }

    mSource.Path = filePath;
    mSource.ParentID = parentID;

    if (false == BuildPreparedView(uiSystem, uiLoader))
    {
        return false;
    }

    return true;
}

bool UIView::Reload(UISystem &uiSystem, UILoader &uiLoader)
{
    if (mState != EUIViewState::Ready)
    {
        return false;
    }

    if (false == uiLoader.PrepareFromFile(mSource.Path))
    {
        return false;
    }

    if (false == Unload(uiSystem))
    {
        return false;
    }

    if (false == BuildPreparedView(uiSystem, uiLoader))
    {
        return false;
    }

    return true;
}

bool UIView::BuildPreparedView(UISystem &uiSystem, UILoader &uiLoader)
{
    const UIElementID rootID = uiLoader.BuildUIFromDescs(uiSystem, mSource.ParentID);
    if (InvalidUIElementID == rootID)
    {
        ResetRuntimeState();
        return false;
    }
    mRootID = rootID;
    mState = EUIViewState::TreeBuilt;

    if (false == CacheElements(uiSystem))
    {
        Unload(uiSystem);
        return false;
    }
    mState = EUIViewState::ElementsCached;

    if (false == InitializeElements(uiSystem))
    {
        Unload(uiSystem);
        return false;
    }
    mState = EUIViewState::Initialized;

    if (false == BindEvents(uiSystem))
    {
        Unload(uiSystem);
        return false;
    }
    mState = EUIViewState::Bound;

    if (false == RefreshView(uiSystem))
    {
        Unload(uiSystem);
        return false;
    }
    mState = EUIViewState::Ready;

    return true;
}

bool UIView::Unload(UISystem &uiSystem)
{
    if (mState == EUIViewState::Unloaded)
    {
        return true;
    }

    if (mRootID != InvalidUIElementID)
    {
        if (false == uiSystem.RemoveUIElement(mRootID))
        {
            return false;
        }
    }

    ResetElementsCached();
    ResetRuntimeState();

    return true;
}

void UIView::Update(UISystem &uiSystem)
{
    if (mState != EUIViewState::Ready)
    {
        return;
    }

    if (false == mIsDirty)
    {
        return;
    }

    if (RefreshView(uiSystem))
    {
        mIsDirty = false;
    }
}

void UIView::ResetRuntimeState()
{
    mRootID = InvalidUIElementID;
    mState = EUIViewState::Unloaded;
    mIsDirty = true;
}

UIElementID UIView::GetRootID() const
{
    return mRootID;
}

void UIView::MarkDirty()
{
    mIsDirty = true;
}
