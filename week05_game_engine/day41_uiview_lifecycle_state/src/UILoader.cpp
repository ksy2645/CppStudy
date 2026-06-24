#include "UILoader.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <unordered_set>

#include "PanelElement.h"
#include "TextElement.h"
#include "ButtonElement.h"

bool UILoader::PrepareFromFile(const std::string &path)
{
    mElementDescs.clear();

    // file parse
    if (false == ParseFile(path))
    {
        mElementDescs.clear();
        return false;
    }

    // ValidateAndResolveParents
    if (false == ValidateAndResolveParents())
    {
        mElementDescs.clear();
        return false;
    }

    int32_t topLevelCount = 0;
    for (const UIElementDesc &desc : mElementDescs)
    {
        if (desc.IndentLevel == 0)
        {
            topLevelCount++;
        }
    }

    if (topLevelCount != 1)
    {
        return false;
    }

    return true;
}

bool UILoader::LoadFromFile(const std::string &path, UISystem &uiSystem, UIElementID parentID)
{
    // file parse & ValidateAndResolveParents
    if (false == PrepareFromFile(path))
    {
        mElementDescs.clear();
        return false;
    }

    // build elements
    if (InvalidUIElementID == BuildUIFromDescs(uiSystem, parentID))
    {
        mElementDescs.clear();
        return false;
    }

    return true;
}

bool UILoader::ParseFile(const std::string &path)
{
    std::ifstream input(path);
    if (false == input.is_open())
    {
        return false;
    }

    mElementDescs.clear();

    std::string line;
    int32_t lineNumber = 0;
    while (std::getline(input, line))
    {
        lineNumber++;
        if (true == ShouldSkipLine(line))
        {
            continue;
        }

        UIElementDesc elementDesc;
        if (false == ParseLine(line, elementDesc, lineNumber))
        {
            std::cout << "UILoader Error Line " << lineNumber << ": Invalid format.\n";
            return false;
        }

        mElementDescs.push_back(elementDesc);
    }

    return true;
}

bool UILoader::ParseLine(const std::string &line, UIElementDesc &outElementDesc, int32_t lineNumber)
{
    outElementDesc = UIElementDesc{};
    outElementDesc.LineNumber = lineNumber;
    outElementDesc.IndentLevel = CountIndentDepth(line);

    std::string trimmedLeft = TrimLeft(line);
    std::stringstream iss(trimmedLeft);
    if (!(iss >>
          outElementDesc.Type >>
          outElementDesc.Name >>
          outElementDesc.Position.X >>
          outElementDesc.Position.Y >>
          outElementDesc.Size.X >>
          outElementDesc.Size.Y))
    {
        return false;
    }

    if (outElementDesc.Type == "Text" || outElementDesc.Type == "Button")
    {
        if (!(iss >> std::quoted(outElementDesc.Text)))
        {
            return false;
        }
    }

    return true;
}

bool UILoader::ShouldSkipLine(const std::string &line)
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

bool UILoader::ValidateAndResolveParents()
{
    if (mElementDescs.empty())
    {
        return false;
    }

    int32_t latestIndentLevel = mElementDescs[0].IndentLevel;
    if (0 != latestIndentLevel)
    {
        return false;
    }

    std::unordered_map<int32_t, std::unordered_set<std::string>> namesByPrent;
    std::vector<int32_t> parentIndexList;
    for (size_t ii = 0; ii < mElementDescs.size(); ++ii)
    {
        UIElementDesc &elementDesc = mElementDescs[ii];
        if (false == IsSupportedType(elementDesc.Type))
        {
            std::cout << "UILoader Error Line " << elementDesc.LineNumber << ": Unsupported UI type.\n";
            return false;
        }

        if (2 <= elementDesc.IndentLevel - latestIndentLevel)
        {
            std::cout << "UILoader Error Line " << elementDesc.LineNumber << ": Invalid depth.\n";
            return false;
        }

        if (elementDesc.IndentLevel == 0)
        {
            elementDesc.ParentIndex = -1;
        }
        else
        {
            elementDesc.ParentIndex = parentIndexList[elementDesc.IndentLevel - 1];
        }

        if (parentIndexList.size() <= elementDesc.IndentLevel)
        {
            parentIndexList.push_back(ii);
        }
        else
        {
            parentIndexList[elementDesc.IndentLevel] = ii;
        }

        auto &names = namesByPrent[elementDesc.ParentIndex];
        if (false == names.insert(elementDesc.Name).second)
        {
            std::cout << "UILoader Error Line " << elementDesc.LineNumber << ": Duplicated child name\n";
            return false;
        }

        // std::cout << elementDesc.ParentIndex << "\n";
        latestIndentLevel = elementDesc.IndentLevel;
    }

    return true;
}

bool UILoader::IsSupportedType(const std::string &type)
{

    return type == "Panel" || type == "Text" || type == "Button";
}

UIElementID UILoader::BuildUIFromDescs(UISystem &uiSystem, UIElementID parentID)
{
    if (mElementDescs.empty())
    {
        return InvalidUIElementID;
    }

    UIElementID rootID = InvalidUIElementID;
    for (size_t ii = 0; ii < mElementDescs.size(); ++ii)
    {
        UIElementDesc &elementDesc = mElementDescs[ii];
        UIElementID actualParentID = parentID;
        if (elementDesc.ParentIndex != -1)
        {
            actualParentID = mElementDescs[elementDesc.ParentIndex].CreatedID;
        }

        elementDesc.CreatedID = CreateFromDesc(uiSystem, elementDesc, actualParentID);
        if (InvalidUIElementID == elementDesc.CreatedID)
        {
            if (rootID != InvalidUIElementID)
            {
                (void)uiSystem.RemoveUIElement(rootID);
            }
            std::cout << "UILoader Error Build Elements " << elementDesc.LineNumber << ": create uielement fail.\n";
            return InvalidUIElementID;
        }

        if (-1 == elementDesc.ParentIndex)
        {
            rootID = elementDesc.CreatedID;
        }
    }

    return mElementDescs[0].CreatedID;
}

UIElementID UILoader::CreateFromDesc(UISystem &uiSystem, const UIElementDesc &elementDesc, UIElementID parentID)
{
    if (elementDesc.Type == "Panel")
    {
        return uiSystem.MakeUIElement<PanelElement>(parentID,
                                                    elementDesc.Name,
                                                    elementDesc.Position,
                                                    elementDesc.Size);
    }
    else if (elementDesc.Type == "Text")
    {
        return uiSystem.MakeUIElement<TextElement>(parentID,
                                                   elementDesc.Name,
                                                   elementDesc.Position,
                                                   elementDesc.Size,
                                                   elementDesc.Text);
    }
    else if (elementDesc.Type == "Button")
    {
        return uiSystem.MakeUIElement<ButtonElement>(parentID,
                                                     elementDesc.Name,
                                                     elementDesc.Position,
                                                     elementDesc.Size,
                                                     elementDesc.Text);
    }

    return InvalidUIElementID;
}

int32_t UILoader::CountIndentDepth(const std::string &line)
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

std::string UILoader::TrimLeft(const std::string &line)
{
    const char *t = " \t";
    std::string trimmedLeft = line;
    trimmedLeft.erase(0, trimmedLeft.find_first_not_of(t));
    return trimmedLeft;
}
