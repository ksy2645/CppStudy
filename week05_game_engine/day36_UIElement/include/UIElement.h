#pragma once

#include <cstdint>
#include <vector>
#include <memory>
#include <string>

enum class EUIType
{
    None,
    Panel,
    Text,
    Button
};
const char *ToString(EUIType type);
EUIType ToEnum(const std::string &type);

using UIElementID = int32_t;

class UIElement
{
public:
    UIElement(UIElementID id, const std::string &name, EUIType type);
    virtual ~UIElement() = default;

    UIElementID GetUIID() const;
    const std::string &GetName() const;
    UIElement *GetParent() const;
    const std::vector<std::unique_ptr<UIElement>> &GetChildren() const;
    void SetIsActive(bool isActive);
    bool GetIsActive() const;

    UIElement *FindUIElement(UIElementID id) const;

    void PrintTree(int32_t depth = 0) const;
    virtual void PrintStatus() const;

private:
    void AddChild(std::unique_ptr<UIElement> child);
    bool RemoveChild(UIElement *child);
    bool RemoveChildByID(UIElementID id);
    void RemoveChildren();

private:
    UIElementID mID;
    UIElement *mParent = nullptr;
    std::vector<std::unique_ptr<UIElement>> mChildren;

protected:
    std::string mName;
    EUIType mType;
    bool mIsActive = true;

    friend class UISystem;
};