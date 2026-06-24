#pragma once

#include <string>
#include <cstdint>

#include "UISystem.h"
#include "Vector2.h"

struct UIElementDesc
{
    int32_t LineNumber = 0;
    int32_t IndentLevel = 0;
    int32_t ParentIndex = -1;

    std::string Type;
    std::string Name;

    Vector2 Position;
    Vector2 Size;

    std::string Text;

    UIElementID CreatedID = InvalidUIElementID;
};

class UILoader
{
public:
    bool PrepareFromFile(const std::string &path);
    UIElementID BuildUIFromDescs(UISystem &uiSystem, UIElementID parentID);
    bool LoadFromFile(const std::string &path, UISystem &uiSystem, UIElementID parentID);

private:
    bool ParseFile(const std::string &path);
    bool ParseLine(const std::string &line, UIElementDesc &outElementDesc, int32_t lineNumber);
    bool ShouldSkipLine(const std::string &line);
    bool ValidateAndResolveParents();
    bool IsSupportedType(const std::string &type);
    UIElementID CreateFromDesc(UISystem &uiSystem, const UIElementDesc &elementDesc, UIElementID parentID);
    int32_t CountIndentDepth(const std::string &line);
    std::string TrimLeft(const std::string &line);

private:
    std::vector<UIElementDesc> mElementDescs;
};