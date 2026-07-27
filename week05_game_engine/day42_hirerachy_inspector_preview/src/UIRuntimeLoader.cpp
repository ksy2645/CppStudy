#include "UIRuntimeLoader.h"

bool UIRuntimeLoader::LoadFromFile(UISystem &uiSystem,
                                   const std::string &filePath,
                                   UIElementID mountParentID,
                                   UIRuntimeBuildResult &outBuildResult)
{
    outBuildResult = UIRuntimeBuildResult{};

    UIDocument temporaryDocument;

    if (!mDocumentLoader.LoadFromFile(
            filePath,
            temporaryDocument))
    {
        return false;
    }

    if (!mRuntimeBuilder.BuildUIFromDocument(
            uiSystem,
            temporaryDocument,
            mountParentID,
            outBuildResult))
    {
        return false;
    }

    return true;
}

bool UIRuntimeLoader::LoadDocumentFromFile(const std::string &filePath, UIDocument &outDocument)
{
    if (!mDocumentLoader.LoadFromFile(
            filePath,
            outDocument))
    {
        return false;
    }

    return true;
}

bool UIRuntimeLoader::BuildFromDocument(UISystem &uiSystem, const UIDocument &document, UIElementID mountParentID, UIRuntimeBuildResult &outBuildResult)
{
    outBuildResult = UIRuntimeBuildResult{};
    if (!mRuntimeBuilder.BuildUIFromDocument(
            uiSystem,
            document,
            mountParentID,
            outBuildResult))
    {
        return false;
    }

    return true;
}
