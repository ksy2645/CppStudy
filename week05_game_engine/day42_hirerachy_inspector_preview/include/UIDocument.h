#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>

#include "UIElement.h"
#include "UIID.h"

struct UIDocumentElement
{
    UIDocumentElement() : LocalRect(Vector2(), Vector2()) {};
    UIDocumentElementID ID = InvalidUIDocumentElementID;
    UIDocumentElementID ParentID = InvalidUIDocumentElementID;

    std::string Type;
    std::string Name;

    UIRect LocalRect;
    std::string Text;

    std::vector<UIDocumentElementID> Children;
};

class UIDocument
{
public:
    void Clear();

    UIDocumentElementID AddElement(UIDocumentElementID parentID,
                                   const std::string &type,
                                   const std::string &name,
                                   const UIRect &localRect,
                                   const std::string &text);

    UIDocumentElement *FindElement(UIDocumentElementID elementID);

    const UIDocumentElement *FindElement(UIDocumentElementID elementID) const;
    bool IsValidateElementName(const std::string &name, UIDocumentElementID parentID, UIDocumentElementID targetID) const;

    bool SetElementPosition(UIDocumentElementID elementID,
                            const Vector2 &position);
    bool SetElementSize(UIDocumentElementID elementID,
                        const Vector2 &size);
    bool SetElementText(UIDocumentElementID elementID,
                        const std::string &text);
    bool SetElementName(UIDocumentElementID elementID,
                        const std::string &name);

    UIDocumentElementID GetRootElementID() const;
    const std::vector<UIDocumentElement> &GetElements() const;

    const std::string &GetFilePath() const;
    void SetFilePath(const std::string &filePath);

    bool IsDirty() const;
    void ClearDirty();

private:
    UIDocumentElementID GenerateElementID();

private:
    std::vector<UIDocumentElement> mElements;
    std::unordered_map<UIDocumentElementID, size_t> mElementIndexByID;
    UIDocumentElementID mRootElementID = InvalidUIDocumentElementID;
    UIDocumentElementID mNextElementID = 1;
    bool mIsDirty = false;

    std::string mFilePath;
};