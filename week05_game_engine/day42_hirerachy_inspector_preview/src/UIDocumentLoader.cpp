#include "UIDocumentLoader.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <unordered_set>

bool UIDocumentLoader::LoadFromFile(const std::string &filePath, UIDocument &outDocument)
{
    UIDocument stagingDocument;
    SourceLineByElementID sourceLineByeElementID;
    // file parse
    if (false == ParseFile(filePath, stagingDocument, sourceLineByeElementID))
    {
        return false;
    }

    // Validate
    if (false == Validate(stagingDocument, sourceLineByeElementID))
    {
        return false;
    }

    stagingDocument.SetFilePath(filePath);
    stagingDocument.ClearDirty();

    outDocument = std::move(stagingDocument);
    return true;
}

bool UIDocumentLoader::ParseFile(const std::string &path, UIDocument &outDocument, SourceLineByElementID &outSourceLineByElementID)
{
    std::ifstream input(path);
    if (false == input.is_open())
    {
        return false;
    }

    std::vector<UIDocumentElementID> latestElementIDByDepth;
    std::string line;
    int32_t lineNumber = 0;
    while (std::getline(input, line))
    {
        lineNumber++;
        if (true == ShouldSkipLine(line))
        {
            continue;
        }

        ParsedLine parsedLine;
        if (false == ParseLine(line, parsedLine, lineNumber))
        {
            std::cout << "UIDocumentLoader Error Line " << lineNumber << ": Invalid format.\n";
            return false;
        }

        const size_t depthIndex = static_cast<size_t>(parsedLine.IndentLevel);
        if (latestElementIDByDepth.size() < depthIndex)
        {
            return false;
        }

        UIDocumentElementID parentID = InvalidUIDocumentElementID;
        if (0 < depthIndex)
        {
            parentID = latestElementIDByDepth[depthIndex - 1];
        }

        const UIDocumentElementID createdID = outDocument.AddElement(parentID, parsedLine.Type, parsedLine.Name, parsedLine.LocalRect, parsedLine.Text);
        if (InvalidUIDocumentElementID == createdID)
        {
            return false;
        }

        if (latestElementIDByDepth.size() <= depthIndex)
        {
            latestElementIDByDepth.push_back(createdID);
        }
        else
        {
            latestElementIDByDepth[depthIndex] = createdID;
        }

        outSourceLineByElementID[createdID] = parsedLine.LineNumber;
    }

    return true;
}

bool UIDocumentLoader::ParseLine(const std::string &line, ParsedLine &outParsedLine, int32_t lineNumber)
{
    outParsedLine.LineNumber = lineNumber;
    outParsedLine.IndentLevel = CountIndentDepth(line);

    std::string trimmedLeft = TrimLeft(line);
    std::stringstream iss(trimmedLeft);
    if (!(iss >>
          outParsedLine.Type >>
          outParsedLine.Name >>
          outParsedLine.LocalRect.Position.X >>
          outParsedLine.LocalRect.Position.Y >>
          outParsedLine.LocalRect.Size.X >>
          outParsedLine.LocalRect.Size.Y))
    {
        return false;
    }

    if (outParsedLine.Type == "Text" || outParsedLine.Type == "Button")
    {
        if (!(iss >> std::quoted(outParsedLine.Text)))
        {
            return false;
        }
    }

    return true;
}

bool UIDocumentLoader::ShouldSkipLine(const std::string &line)
{
    std::string trimmedLeft = TrimLeft(line);
    if (trimmedLeft.empty())
    {
        return true;
    }

    if (trimmedLeft.at(0) == '#')
    {
        return true;
    }

    return false;
}

bool UIDocumentLoader::Validate(UIDocument &outDocument, const SourceLineByElementID &sourceLineByElementID)
{
    const std::vector<UIDocumentElement> &elements = outDocument.GetElements();
    if (elements.empty())
    {
        return false;
    }

    std::unordered_map<UIDocumentElementID, std::unordered_set<std::string>> namesByPrent;
    std::vector<int32_t> parentIndexList;
    for (size_t ii = 0; ii < elements.size(); ++ii)
    {
        const UIDocumentElement &element = elements[ii];
        auto sourceLineIter = sourceLineByElementID.find(element.ID);
        if (sourceLineByElementID.end() == sourceLineIter)
        {
            std::cout << "UIDocumentLoader Error : source code err.\n";
            return false;
        }

        if (false == IsSupportedType(element.Type))
        {
            std::cout << "UIDocumentLoader Error Line " << sourceLineIter->second << ": Unsupported UI type.\n";
            return false;
        }

        auto &names = namesByPrent[element.ParentID];
        if (false == names.insert(element.Name).second)
        {
            std::cout << "UIDocumentLoader Error Line " << sourceLineIter->second << ": Duplicated child name\n";
            return false;
        }
    }

    return true;
}

bool UIDocumentLoader::IsSupportedType(const std::string &type)
{
    if (type == "Panel")
    {
        return true;
    }
    else if (type == "Text")
    {
        return true;
    }
    else if (type == "Button")
    {
        return true;
    }
    return false;
}

int32_t UIDocumentLoader::CountIndentDepth(const std::string &line)
{
    int32_t spaceCount = 0;
    for (char ch : line)
    {
        if (ch != ' ')
        {
            break;
        }
        spaceCount++;
    }

    return spaceCount / 2;
}

std::string UIDocumentLoader::TrimLeft(const std::string &line)
{
    const char *t = " \t";
    std::string trimmedLeft = line;
    trimmedLeft.erase(0, trimmedLeft.find_first_not_of(t));
    return trimmedLeft;
}
