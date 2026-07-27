#include "UIRuntimeBuilder.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <unordered_set>

#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"

UIElementID UIRuntimeBuilder::BuildUIFromDocument(UISystem &uiSystem,
                                                  const UIDocument &document,
                                                  UIElementID mountParentID,
                                                  UIRuntimeBuildResult &outDocumentResult)
{
    outDocumentResult = UIRuntimeBuildResult{};

    if (nullptr == uiSystem.FindUIElementByID(mountParentID))
    {
        return InvalidUIElementID;
    }

    if (InvalidUIDocumentElementID == document.GetRootElementID())
    {
        return InvalidUIElementID;
    }

    if (false == BuildElementRecursive(uiSystem, document, document.GetRootElementID(), mountParentID, outDocumentResult))
    {
        if (InvalidUIElementID != outDocumentResult.RootID)
        {
            uiSystem.RemoveUIElement(outDocumentResult.RootID);
        }

        outDocumentResult = UIRuntimeBuildResult{};
        return InvalidUIElementID;
    }

    return outDocumentResult.RootID;
}

bool UIRuntimeBuilder::BuildElementRecursive(UISystem &uiSystem,
                                             const UIDocument &document,
                                             UIDocumentElementID documentElementID,
                                             UIElementID runtimeParentID,
                                             UIRuntimeBuildResult &outResult)
{
    const UIDocumentElement *documentElement = document.FindElement(documentElementID);
    if (nullptr == documentElement)
    {
        return false;
    }

    // UIElementID actualParentID = runtimeParentID;
    // if (documentElement->ParentID != InvalidUIDocumentElementID)
    // {
    //     const auto parentIter = outResult.RuntimeIDByDocumentID.find(documentElement->ParentID);
    //     if (outResult.RuntimeIDByDocumentID.end() == parentIter)
    //     {
    //         return false;
    //     }
    //     actualParentID = parentIter->second;
    // }

    UIElementID createdID = CreateFromDocument(uiSystem, *documentElement, runtimeParentID);
    if (InvalidUIElementID == createdID)
    {
        return false;
    }

    {
        UIElement *runtimeElement = uiSystem.FindUIElementByID(createdID);
        if (nullptr == runtimeElement)
        {
            return false;
        }

        runtimeElement->SetDocumentID(documentElement->ID);
    }

    if (documentElement->ParentID == InvalidUIDocumentElementID)
    {
        outResult.RootID = createdID;
    }

    const auto insertResult = outResult.RuntimeIDByDocumentID.emplace(documentElement->ID, createdID);
    if (false == insertResult.second)
    {
        return false;
    }

    for (UIDocumentElementID childDocumentID : documentElement->Children)
    {
        if (false == BuildElementRecursive(uiSystem, document, childDocumentID, createdID, outResult))
        {
            return false;
        }
    }

    return true;
}

UIElementID UIRuntimeBuilder::CreateFromDocument(UISystem &uiSystem, const UIDocumentElement &element, UIElementID parentID)
{
    if (element.Type == "Panel")
    {
        return uiSystem.MakeUIElement<PanelElement>(parentID,
                                                    element.Name,
                                                    element.LocalRect.Position,
                                                    element.LocalRect.Size);
    }
    else if (element.Type == "Text")
    {
        return uiSystem.MakeUIElement<TextElement>(parentID,
                                                   element.Name,
                                                   element.LocalRect.Position,
                                                   element.LocalRect.Size,
                                                   element.Text);
    }
    else if (element.Type == "Button")
    {
        return uiSystem.MakeUIElement<ButtonElement>(parentID,
                                                     element.Name,
                                                     element.LocalRect.Position,
                                                     element.LocalRect.Size,
                                                     element.Text);
    }

    return InvalidUIElementID;
}