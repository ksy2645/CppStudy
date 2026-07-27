#pragma once

#include <string>
#include "UIDocument.h"
#include "UIElement.h"

using SourceLineByElementID = std::unordered_map<UIDocumentElementID, int32_t>;
struct ParsedLine
{
    ParsedLine() : LocalRect(Vector2(), Vector2()) {};
    int32_t LineNumber = 0;
    int32_t IndentLevel = 0;

    std::string Type;
    std::string Name;
    std::string Text;

    UIRect LocalRect;
};

class UIDocumentLoader
{
public:
    bool LoadFromFile(const std::string &filePath, UIDocument &outDocument);

private:
    bool ParseFile(const std::string &path, UIDocument &outDocument, SourceLineByElementID &outSourceLineByElementID);
    bool ParseLine(const std::string &line, ParsedLine &outParsedLine, int32_t lineNumber);
    bool ShouldSkipLine(const std::string &line);
    bool Validate(UIDocument &outDocument, const SourceLineByElementID &sourceLineByElementID);
    bool IsSupportedType(const std::string &type);
    int32_t CountIndentDepth(const std::string &line);
    std::string TrimLeft(const std::string &line);
};