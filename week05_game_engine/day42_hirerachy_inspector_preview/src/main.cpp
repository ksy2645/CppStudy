#include <iostream>
#include <conio.h>

#include "UISystem.h"
#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"
#include "InventoryUIView.h"
#include "UIRuntimeLoader.h"
#include "UIEditorSession.h"

void TestUIEditorSession()
{
    UISystem uiSystem;
    UIEditorSession editorSession;
    UIDocumentLoader documentLoader;
    UIRuntimeBuilder runtimeBuilder;
    std::string filePath = "../UI/InventoryPanel.txt";
    UIElement *rootPtr = uiSystem.GetRoot();
    if (nullptr == rootPtr)
    {
        return;
    }

    editorSession.OpenDocument(uiSystem, documentLoader, runtimeBuilder, filePath, rootPtr->GetUIID());
    editorSession.PrintHierarchy();

    editorSession.SelectElement(3);
    editorSession.PrintInspector();

    editorSession.SetSelectedPosition(Vector2(100.f, 120.f));

    std::cout << "Document Dirty: " << editorSession.GetDocument().IsDirty() << "\n";
    std::cout << "Preview Dirty: " << editorSession.IsPreviewDirty() << "\n";

    editorSession.RebuildPreview(uiSystem, runtimeBuilder);

    editorSession.PrintInspector();
}

void TestBasicFuction()
{
    UIRuntimeLoader uiLoader;
    UISystem uiSystem;
    UIElement *rootPtr = uiSystem.GetRoot();
    if (nullptr == rootPtr)
    {
        return;
    }

    InventoryUIView inventoryUI;
    inventoryUI.Load(uiSystem, uiLoader, "../UI/InventoryPanel.txt", rootPtr->GetUIID());

    // rootPtr->PrintTree();

    inventoryUI.Test(uiSystem);

    std::cout << "==================\n";
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(130.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(270.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(10.f, 10.f), EMouseButton::Left});

    (void)_getch();
    inventoryUI.Reload(uiSystem, uiLoader);

    // uiSystem.RouteMouseClick(MouseEvent{Vector2(130.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(270.f, 130.f), EMouseButton::Left});
    // uiSystem.RouteMouseClick(MouseEvent{Vector2(10.f, 10.f), EMouseButton::Left});

    inventoryUI.Test(uiSystem);
}

int main()
{
    TestUIEditorSession();
    // TestBasicFuction();
    return 0;
}