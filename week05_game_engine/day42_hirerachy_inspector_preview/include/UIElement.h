#pragma once

#include <cstdint>
#include <vector>
#include <memory>
#include <string>

#include "Vector2.h"
#include "UIID.h"

enum class EUIType
{
    None,
    Panel,
    Text,
    Button
};
const char *ToString(EUIType type);
EUIType ToEnum(const std::string &type);

struct UIRect
{
    Vector2 Position;
    Vector2 Size;

    UIRect(const Vector2 &pos,
           const Vector2 &size);

    void SetSize(const Vector2 &size);
};

class UIElement
{
public:
    UIElement(UIElementID id,
              const std::string &name,
              EUIType type,
              const Vector2 &position = Vector2(0.f, 0.f),
              const Vector2 &size = Vector2(100.f, 0.f));
    virtual ~UIElement() = default;

    UIElementID GetUIID() const;
    const std::string &GetName() const;
    EUIType GetType() const;
    UIElement *GetParent() const;
    const std::vector<std::unique_ptr<UIElement>> &GetChildren() const;
    void SetIsActive(bool isActive);
    bool GetIsActive() const;

    void SetLocalPosition(const Vector2 &position);
    void SetSize(const Vector2 &size);

    void SetDocumentID(UIDocumentElementID id);
    UIDocumentElementID GetDocumentID() const;

    Vector2 GetWorldPosition() const;
    bool ContainPoint(const Vector2 &point) const;

    void PrintTree(int32_t depth = 0) const;
    virtual void PrintStatus() const;

private:
    void AddChild(std::unique_ptr<UIElement> child);
    bool RemoveChild(UIElement *child);

private:
    UIElementID mID = InvalidUIElementID;
    UIElement *mParent = nullptr;
    std::vector<std::unique_ptr<UIElement>> mChildren;
    UIDocumentElementID mDocumentID = InvalidUIDocumentElementID;

protected:
    std::string mName;
    EUIType mType;
    bool mIsActive = true;

    UIRect mLocalUIRect;

    friend class UISystem;
};