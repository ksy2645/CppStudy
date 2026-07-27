#include "UIDocument.h"

UIDocumentElementID UIDocument::GenerateElementID()
{
    return mNextElementID++;
}

UIDocumentElementID UIDocument::GetRootElementID() const
{
    return mRootElementID;
}

const std::vector<UIDocumentElement> &UIDocument::GetElements() const
{
    return mElements;
}

const std::string &UIDocument::GetFilePath() const
{
    return mFilePath;
}

void UIDocument::SetFilePath(const std::string &filePath)
{
    mFilePath = filePath;
}

bool UIDocument::IsDirty() const
{
    return mIsDirty;
}

void UIDocument::ClearDirty()
{
    mIsDirty = false;
}

void UIDocument::Clear()
{
    mElements.clear();
    mElementIndexByID.clear();
    mRootElementID = InvalidUIDocumentElementID;
    mNextElementID = 1;
    mFilePath.clear();
    mIsDirty = false;
}

UIDocumentElementID UIDocument::AddElement(UIDocumentElementID parentID, const std::string &type, const std::string &name, const UIRect &localRect, const std::string &text)
{
    const bool isRootCreate = parentID == InvalidUIDocumentElementID;
    if (isRootCreate)
    {
        if (mRootElementID != InvalidUIDocumentElementID)
        {
            return InvalidUIDocumentElementID;
        }
    }
    else
    {
        const UIDocumentElement *parentElement = FindElement(parentID);
        if (nullptr == parentElement)
        {
            return InvalidUIDocumentElementID;
        }

        if (false == IsValidateElementName(name, parentID, InvalidUIDocumentElementID))
        {
            return InvalidUIDocumentElementID;
        }
    }

    UIDocumentElementID createdID = GenerateElementID();

    UIDocumentElement element;
    element.ParentID = parentID;
    element.Type = type;
    element.Name = name;
    element.LocalRect = localRect;
    element.Text = text;
    element.ID = createdID;

    mElements.push_back(std::move(element));
    mElementIndexByID[createdID] = mElements.size() - 1;

    if (InvalidUIDocumentElementID == parentID)
    {
        mRootElementID = createdID;
    }
    else
    {
        UIDocumentElement *parent = FindElement(parentID);
        if (nullptr == parent)
        {
            return InvalidUIDocumentElementID;
        }

        parent->Children.push_back(createdID);
    }

    mIsDirty = true;

    return createdID;
}

UIDocumentElement *UIDocument::FindElement(UIDocumentElementID elementID)
{
    auto iter = mElementIndexByID.find(elementID);
    if (iter == mElementIndexByID.end())
    {
        return nullptr;
    }

    const size_t index = iter->second;
    if (mElements.size() <= index)
    {
        return nullptr;
    };

    return &mElements[index];
}

const UIDocumentElement *UIDocument::FindElement(UIDocumentElementID elementID) const
{
    auto iter = mElementIndexByID.find(elementID);
    if (iter == mElementIndexByID.end())
    {
        return nullptr;
    }

    const size_t index = iter->second;
    if (mElements.size() <= index)
    {
        return nullptr;
    };

    return &mElements[index];
}

bool UIDocument::IsValidateElementName(const std::string &name, UIDocumentElementID parentID, UIDocumentElementID targetID) const
{
    if (InvalidUIDocumentElementID == parentID)
    {
        return false;
    }

    const UIDocumentElement *parent = FindElement(parentID);
    if (nullptr == parent)
    {
        return false;
    }

    if (const UIDocumentElement *target = FindElement(targetID))
    {
        if (target->ParentID != parentID)
        {
            return false;
        }
    }

    for (const UIDocumentElementID childID : parent->Children)
    {
        if (childID == targetID)
        {
            continue;
        }

        const UIDocumentElement *child = FindElement(childID);
        if (nullptr == child)
        {
            return false;
        }

        if (child->Name == name)
        {
            return false;
        }
    }

    return true;
}

bool UIDocument::SetElementPosition(UIDocumentElementID elementID, const Vector2 &position)
{
    UIDocumentElement *element = FindElement(elementID);
    if (nullptr == element)
    {
        return false;
    }

    if (element->LocalRect.Position == position)
    {
        return true;
    }

    element->LocalRect.Position = position;
    mIsDirty = true;
    return true;
}

bool UIDocument::SetElementSize(UIDocumentElementID elementID, const Vector2 &size)
{
    UIDocumentElement *element = FindElement(elementID);
    if (nullptr == element)
    {
        return false;
    }

    if (element->LocalRect.Size == size)
    {
        return true;
    }

    element->LocalRect.Size = size;
    mIsDirty = true;
    return true;
}

bool UIDocument::SetElementText(UIDocumentElementID elementID, const std::string &text)
{
    UIDocumentElement *element = FindElement(elementID);
    if (nullptr == element)
    {
        return false;
    }

    if (element->Text == text)
    {
        return true;
    }

    element->Text = text;
    mIsDirty = true;
    return true;
}

bool UIDocument::SetElementName(UIDocumentElementID elementID, const std::string &name)
{
    UIDocumentElement *element = FindElement(elementID);
    if (nullptr == element)
    {
        return false;
    }

    if (element->Name == name)
    {
        return true;
    }

    if (elementID != mRootElementID)
    {
        if (false == IsValidateElementName(name, element->ParentID, elementID))
        {
            return false;
        }
    }

    element->Name = name;
    mIsDirty = true;
    return true;
}

// bool UIDocumentLoader::Validate(UIDocument &outDocument, const SourceLineByElementID &sourceLineByElementID)
// {
//     const std::vector<UIDocumentElement> &elements = outDocument.GetElements();
//     if (elements.empty())
//     {
//         return false;
//     }

//     std::unordered_map<UIDocumentElementID, std::unordered_set<std::string>> namesByPrent;
//     std::vector<int32_t> parentIndexList;
//     for (size_t ii = 0; ii < elements.size(); ++ii)
//     {
//         const UIDocumentElement &element = elements[ii];
//         auto sourceLineIter = sourceLineByElementID.find(element.ID);
//         if (sourceLineByElementID.end() == sourceLineIter)
//         {
//             std::cout << "UIDocumentLoader Error : source code err.\n";
//             return false;
//         }

//         if (false == IsSupportedType(element.Type))
//         {
//             std::cout << "UIDocumentLoader Error Line " << sourceLineIter->second << ": Unsupported UI type.\n";
//             return false;
//         }

//         auto &names = namesByPrent[element.ParentID];
//         if (false == names.insert(element.Name).second)
//         {
//             std::cout << "UIDocumentLoader Error Line " << sourceLineIter->second << ": Duplicated child name\n";
//             return false;
//         }
//     }

//     return true;
// }