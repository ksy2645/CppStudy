#pragma once

#include "UIDocumentLoader.h"
#include "UIRuntimeBuilder.h"

class UIRuntimeLoader
{
public:
    bool LoadFromFile(UISystem &uiSystem,
                      const std::string &filePath,
                      UIElementID mountParentID,
                      UIRuntimeBuildResult &outBuildResult);

    bool LoadDocumentFromFile(const std::string &filePath, UIDocument &outDocument);
    bool BuildFromDocument(UISystem &uiSystem, const UIDocument &document, UIElementID mountParentID, UIRuntimeBuildResult &outBuildResult);

private:
    UIDocumentLoader mDocumentLoader;
    UIRuntimeBuilder mRuntimeBuilder;
};