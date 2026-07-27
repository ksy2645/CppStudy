#pragma once

#include "UISystem.h"
#include "UIRuntimeBuilder.h"
#include "UIDocumentLoader.h"

class UIEditorSession
{
public:
    bool OpenDocument(UISystem &uiSystem,
                      UIDocumentLoader &documentLoader,
                      UIRuntimeBuilder &runtimeBuilder,
                      const std::string &filePath,
                      UIElementID previewMountParentID);

    bool CloseDocument(UISystem &uiSystem);
    bool RebuildPreview(UISystem &uiSystem, UIRuntimeBuilder &runtimeBuilder);
    const UIDocument &GetDocument() const;

    bool SelectElement(UIDocumentElementID documentElementID);
    void ClearSelection();
    const UIDocumentElement *GetSelectedElement() const;

    bool SetSelectedPosition(const Vector2 &position);
    bool SetSelectedSize(const Vector2 &size);
    bool SetSelectedName(const std::string &name);
    bool SetSelectedText(const std::string &text);

    void PrintHierarchy() const;
    void PrintInspector() const;

    bool IsPreviewDirty() const;

private:
    void PrintHierarchyRecursive(UIDocumentElementID elementID, int32_t depth) const;
    void ResetPreviewState();
    bool HasDocument() const;

private:
    UIDocument mDocument;

    UIDocumentElementID mSelectedElementID = InvalidUIDocumentElementID;
    UIElementID mPreviewMountedParentID = InvalidUIElementID;

    UIRuntimeBuildResult mPreviewBuildResult;

    bool mIsPreviewDirty = false;
};