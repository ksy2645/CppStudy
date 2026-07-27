#pragma once

#include <string>
#include <cstdint>

#include "UISystem.h"
#include "UIDocument.h"
#include "Vector2.h"
struct UIRuntimeBuildResult
{
    UIElementID RootID = InvalidUIElementID;
    std::unordered_map<UIDocumentElementID, UIElementID> RuntimeIDByDocumentID;
};
class UIRuntimeBuilder
{
public:
    UIElementID BuildUIFromDocument(UISystem &uiSystem,
                                    const UIDocument &document,
                                    UIElementID mountParentID,
                                    UIRuntimeBuildResult &outDocumentResult);

private:
    bool BuildElementRecursive(UISystem &uiSystem,
                               const UIDocument &document,
                               UIDocumentElementID documentElementID,
                               UIElementID runtimeParentID,
                               UIRuntimeBuildResult &outResult);

    UIElementID CreateFromDocument(UISystem &uiSystem, const UIDocumentElement &element, UIElementID parentID);
};