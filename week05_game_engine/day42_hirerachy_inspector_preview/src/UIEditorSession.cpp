#include <iostream>
#include <string>

#include "UIEditorSession.h"

bool UIEditorSession::OpenDocument(UISystem &uiSystem,
                                   UIDocumentLoader &documentLoader,
                                   UIRuntimeBuilder &runtimeBuilder,
                                   const std::string &filePath,
                                   UIElementID previewMountParentID)
{
    if (HasDocument())
    {
        return false;
    }

    if (nullptr == uiSystem.FindUIElementByID(previewMountParentID))
    {
        return false;
    }

    UIDocument stagingDocument;

    if (false == documentLoader.LoadFromFile(filePath, stagingDocument))
    {
        return false;
    }

    mDocument = std::move(stagingDocument);
    mPreviewMountedParentID = previewMountParentID;

    if (false == RebuildPreview(uiSystem, runtimeBuilder))
    {
        mDocument.Clear();
        mPreviewMountedParentID = InvalidUIElementID;
        return false;
    }

    mSelectedElementID = mDocument.GetRootElementID();

    return true;
}

bool UIEditorSession::CloseDocument(UISystem &uiSystem)
{
    if (InvalidUIElementID != mPreviewBuildResult.RootID)
    {
        if (false == uiSystem.RemoveUIElement(mPreviewBuildResult.RootID))
        {
            return false;
        }
    }

    ResetPreviewState();

    mDocument.Clear();

    mSelectedElementID = InvalidUIDocumentElementID;
    mPreviewMountedParentID = InvalidUIElementID;

    mIsPreviewDirty = false;

    return true;
}

bool UIEditorSession::RebuildPreview(UISystem &uiSystem, UIRuntimeBuilder &runtimeBuilder)
{
    if (false == HasDocument())
    {
        return false;
    }

    if (InvalidUIElementID == mPreviewMountedParentID)
    {
        return false;
    }

    if (InvalidUIElementID != mPreviewBuildResult.RootID)
    {
        if (false == uiSystem.RemoveUIElement(mPreviewBuildResult.RootID))
        {
            return false;
        }
    }

    ResetPreviewState();

    UIRuntimeBuildResult newBuildResult;

    if (false == runtimeBuilder.BuildUIFromDocument(uiSystem, mDocument, mPreviewMountedParentID, newBuildResult))
    {
        mIsPreviewDirty = true;
        return false;
    }

    mPreviewBuildResult = std::move(newBuildResult);
    mIsPreviewDirty = false;

    return true;
}

const UIDocument &UIEditorSession::GetDocument() const
{
    return mDocument;
}

bool UIEditorSession::SelectElement(UIDocumentElementID documentElementID)
{
    if (nullptr == mDocument.FindElement(documentElementID))
    {
        return false;
    }

    mSelectedElementID = documentElementID;

    return true;
}

void UIEditorSession::ClearSelection()
{
    mSelectedElementID = InvalidUIDocumentElementID;
}

const UIDocumentElement *UIEditorSession::GetSelectedElement() const
{
    if (InvalidUIDocumentElementID == mSelectedElementID)
    {
        return nullptr;
    }

    return mDocument.FindElement(mSelectedElementID);
}

bool UIEditorSession::SetSelectedPosition(const Vector2 &position)
{
    // if (InvalidUIDocumentElementID == mSelectedElementID)
    // {
    //     return false;
    // }

    const UIDocumentElement *selectedElement = GetSelectedElement();
    if (nullptr == selectedElement)
    {
        return false;
    }

    if (selectedElement->LocalRect.Position == position)
    {
        return true;
    }

    if (false == mDocument.SetElementPosition(mSelectedElementID, position))
    {
        return false;
    }

    mIsPreviewDirty = true;
    return true;
}

bool UIEditorSession::SetSelectedSize(const Vector2 &size)
{
    // if (InvalidUIDocumentElementID == mSelectedElementID)
    // {
    //     return false;
    // }

    if (size.X <= 0.f || size.Y <= 0.f)
    {
        return false;
    }

    const UIDocumentElement *selectedElement = GetSelectedElement();
    if (nullptr == selectedElement)
    {
        return false;
    }

    if (selectedElement->LocalRect.Size == size)
    {
        return true;
    }

    if (false == mDocument.SetElementSize(mSelectedElementID, size))
    {
        return false;
    }

    mIsPreviewDirty = true;
    return true;
}

bool UIEditorSession::SetSelectedName(const std::string &name)
{
    // if (InvalidUIDocumentElementID == mSelectedElementID)
    // {
    //     return false;
    // }

    const UIDocumentElement *selectedElement = GetSelectedElement();
    if (nullptr == selectedElement)
    {
        return false;
    }

    if (selectedElement->Name == name)
    {
        return true;
    }

    if (false == mDocument.SetElementName(mSelectedElementID, name))
    {
        return false;
    }

    mIsPreviewDirty = true;
    return true;
}

bool UIEditorSession::SetSelectedText(const std::string &text)
{
    // if (InvalidUIDocumentElementID == mSelectedElementID)
    // {
    //     return false;
    // }

    const UIDocumentElement *selectedElement = GetSelectedElement();
    if (nullptr == selectedElement)
    {
        return false;
    }

    if (selectedElement->Text == text)
    {
        return true;
    }

    if (false == mDocument.SetElementText(mSelectedElementID, text))
    {
        return false;
    }

    mIsPreviewDirty = true;
    return true;
}

void UIEditorSession::PrintHierarchyRecursive(UIDocumentElementID elementID, int32_t depth) const
{
    const UIDocumentElement *element = mDocument.FindElement(elementID);
    if (nullptr == element)
    {
        return;
    }

    // Indent
    std::cout << std::string(static_cast<size_t>(depth) * 2, ' ');

    if (elementID == mSelectedElementID)
    {
        std::cout << "> ";
    }
    else
    {
        std::cout << "  ";
    }

    std::cout << "[" << element->ID << "] " << element->Name << "\n";

    for (const UIDocumentElementID childID : element->Children)
    {
        PrintHierarchyRecursive(childID, depth + 1);
    }
}

void UIEditorSession::ResetPreviewState()
{
    mPreviewBuildResult = UIRuntimeBuildResult{};
}

void UIEditorSession::PrintHierarchy() const
{
    const UIDocumentElementID rootID = mDocument.GetRootElementID();

    if (InvalidUIDocumentElementID == rootID)
    {
        std::cout << "No document is open.\n";
        return;
    }

    PrintHierarchyRecursive(rootID, 0);
}

void UIEditorSession::PrintInspector() const
{
    const UIDocumentElement *element = GetSelectedElement();

    if (nullptr == element)
    {
        return;
    }

    std::cout << "=== Inspector ===\n";
    std::cout << "ID       : " << element->ID << "\n";
    std::cout << "ParentID : " << element->ParentID << "\n";
    std::cout << "Name     : " << element->Name << "\n";
    std::cout << "Position : (" << element->LocalRect.Position.X << ", "
              << element->LocalRect.Position.Y << ")\n";

    std::cout << "Size     : (" << element->LocalRect.Size.X << ", "
              << element->LocalRect.Size.Y << ")\n";

    std::cout << "Text     : " << element->Text << "\n";
}

bool UIEditorSession::IsPreviewDirty() const
{
    return mIsPreviewDirty;
}

bool UIEditorSession::HasDocument() const
{
    return InvalidUIDocumentElementID != mDocument.GetRootElementID();
}
