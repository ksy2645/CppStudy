#include "UIView.h"

bool UIView::Load(UISystem &uiSystem, UIRuntimeLoader &uiLoader, const std::string &filePath, UIElementID mountParentID)
{
    if (mState != EUIViewState::Unloaded)
    {
        return false;
    }

    UIRuntimeBuildResult buildResult;
    if (false == uiLoader.LoadFromFile(uiSystem,
                                       filePath,
                                       mountParentID,
                                       buildResult))
    {
        return false;
    }

    mSource.Path = filePath;
    mSource.ParentID = mountParentID;
    mRootID = buildResult.RootID;

    if (false == BuildViewState(uiSystem))
    {
        return false;
    }

    return true;
}

bool UIView::Reload(UISystem &uiSystem, UIRuntimeLoader &uiLoader)
{
    if (mState != EUIViewState::Ready)
    {
        return false;
    }

    UIDocument newDocument;
    if (false == uiLoader.LoadDocumentFromFile(mSource.Path, newDocument))
    {
        return false;
    }

    if (false == Unload(uiSystem))
    {
        return false;
    }

    UIRuntimeBuildResult buildResult;
    if (false == uiLoader.BuildFromDocument(uiSystem, newDocument, mSource.ParentID, buildResult))
    {
        return false;
    }

    mRootID = buildResult.RootID;

    if (false == BuildViewState(uiSystem))
    {
        return false;
    }

    return true;
}

bool UIView::BuildViewState(UISystem &uiSystem)
{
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
