#include "SaveSystem.h"

#include <iomanip>

namespace
{
    constexpr const char *SAVE_DATA_PATH_INVEN = "../save/inventory_save.txt";
    constexpr const char *SAVE_DATA_PATH_PLAYER = "../save/player_save.txt";
    constexpr const char SAVE_DATA_SPLITTER = '\t';
    constexpr const char *TAG_VERSION = "Version";
    constexpr const char *TAG_PLAYER = "Player";
    constexpr const char *TAG_ITEM = "Item";
}

// When saving strings, use std::quoted to save and load them.
// outFile << slotSaveData.Id << '\t' << slotSaveData.Count << '\t' << std::quoted(memo) << '\n';
ESaveResult SaveSystem::WriteInventorySlotRaw(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData)
{
    mLastError.clear();
    if (!(outFile << saveSlotData.Id << SAVE_DATA_SPLITTER << saveSlotData.Count << '\n'))
    {
        return Fail(ESaveResult::InvalidDataFormat, "Write failed: invalid data format.");
    }
    return ESaveResult::Success;
}

ESaveResult SaveSystem::ReadInventorySlotRaw(std::ifstream &inFile, InventorySlotSaveData &outSaveSlotData)
{
    mLastError.clear();
    int64_t id = 0;
    int64_t count = 0;
    if (!(inFile >> id >> count))
    {
        return Fail(ESaveResult::InvalidDataFormat, "Read failed: invalid data format.");
    }

    if (id <= 0)
    {
        return Fail(ESaveResult::InvalidItemID, "Read failed: invalid id value.");
    }

    if (count <= 0)
    {
        return Fail(ESaveResult::InvalidItemCount, "Read failed: invalid count value.");
    }

    outSaveSlotData.Id = static_cast<itemID>(id);
    outSaveSlotData.Count = static_cast<itemCount>(count);
    return ESaveResult::Success;
}

SaveSystem::SaveSystem()
    : mPlayerPath(SAVE_DATA_PATH_PLAYER), mInvenPath(SAVE_DATA_PATH_INVEN)
{
}

SaveSystem::SaveSystem(const std::string &playerPath, const std::string &invenPath)
    : mPlayerPath(playerPath), mInvenPath(invenPath)
{
}

ESaveResult SaveSystem::SaveInventoryToFileRaw(const InventorySaveData &saveData)
{
    mLastError.clear();
    std::ofstream outFile(mInvenPath);
    if (false == outFile.is_open())
    {
        return Fail(ESaveResult::FileStreamNotOpen, "Save failed: Failed to open file stream.");
    }

    for (const InventorySlotSaveData &slotSaveData : saveData.Slots)
    {
        const ESaveResult result = WriteInventorySlotRaw(outFile, slotSaveData);
        if (ESaveResult::Success != result)
        {
            return result;
        }
    }

    return ESaveResult::Success;
}

ESaveResult SaveSystem::LoadInventoryFromFileRaw(InventorySaveData &outSaveData)
{
    mLastError.clear();
    outSaveData.Slots.clear();

    std::ifstream inFile(mInvenPath);
    if (false == inFile.is_open())
    {
        return Fail(ESaveResult::FileStreamNotOpen, "Load failed: Failed to open file stream.");
    }

    InventorySlotSaveData saveSlotData;
    while (ESaveResult::Success == ReadInventorySlotRaw(inFile, saveSlotData))
    {
        outSaveData.Slots.push_back(saveSlotData);
    }

    if (inFile.eof())
    {
        return ESaveResult::Success;
    }
    else
    {
        return Fail(ESaveResult::FileStreamRemain, "Load failed: Remain file stream.");
    }
}

ESaveResult SaveSystem::WriteInventorySlotTagged(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData)
{
    mLastError.clear();
    if (!(outFile << TAG_ITEM << SAVE_DATA_SPLITTER << saveSlotData.Id << SAVE_DATA_SPLITTER << saveSlotData.Count << '\n'))
    {
        return Fail(ESaveResult::InvalidDataFormat, "Write failed: invalid data format.");
    }
    return ESaveResult::Success;
}

ESaveResult SaveSystem::Fail(ESaveResult result, const std::string &errStr)
{
    mLastError = errStr;
    return result;
}

ESaveResult SaveSystem::SavePlayerToFileTagged(const PlayerSaveData &saveData)
{
    mLastError.clear();
    std::ofstream outFile(mPlayerPath);
    if (false == outFile.is_open())
    {
        return Fail(ESaveResult::FileStreamNotOpen, "Save failed: Failed to open file stream.");
    }

    outFile << TAG_VERSION << SAVE_DATA_SPLITTER << SAVE_DATA_VERSION << '\n';
    outFile << TAG_PLAYER << SAVE_DATA_SPLITTER << std::quoted(saveData.PlayerName) << '\n';
    for (const InventorySlotSaveData &slotSaveData : saveData.Inventory.Slots)
    {
        const ESaveResult result = WriteInventorySlotTagged(outFile, slotSaveData);
        if (ESaveResult::Success != result)
        {
            return result;
        }
    }

    return ESaveResult::Success;
}

ESaveResult SaveSystem::LoadPlayerFromFileTagged(PlayerSaveData &outSaveData)
{
    mLastError.clear();
    outSaveData.Inventory.Slots.clear();
    outSaveData.PlayerName.clear();
    outSaveData.Version = 0;

    std::ifstream inFile(mPlayerPath);
    if (false == inFile.is_open())
    {
        return Fail(ESaveResult::FileStreamNotOpen, "Load failed: Failed to open file stream.");
    }

    std::string tag;
    while (inFile >> tag)
    {
        if (tag == TAG_VERSION)
        {
            if (!(inFile >> outSaveData.Version))
            {
                return Fail(ESaveResult::InvalidDataFormat, "Read failed: invalid data format.");
            }
        }
        else if (tag == TAG_PLAYER)
        {
            if (!(inFile >> std::quoted(outSaveData.PlayerName)))
            {
                return Fail(ESaveResult::InvalidDataFormat, "Read failed: invalid data format.");
            }
        }
        else if (tag == TAG_ITEM)
        {
            InventorySlotSaveData slotSaveData;
            const ESaveResult result = ReadInventorySlotRaw(inFile, slotSaveData);
            if (ESaveResult::Success != result)
            {
                return result;
            }

            outSaveData.Inventory.Slots.push_back(std::move(slotSaveData));
        }
        else
        {
            return Fail(ESaveResult::UndefinedTag, "Read failed: Undefined Tag.");
        }
    }

    if (inFile.eof())
    {
        return ESaveResult::Success;
    }
    else
    {
        return Fail(ESaveResult::FileStreamRemain, "Load failed: Remain file stream.");
    }
}

const std::string &SaveSystem::GetLastError() const
{
    return mLastError;
}

const char *ToString(ESaveResult result)
{
    switch (result)
    {
    case ESaveResult::Success:
        return "Success";
    case ESaveResult::InvalidItemID:
        return "InvalidItemID";
    case ESaveResult::InvalidItemCount:
        return "InvalidItemCount";
    case ESaveResult::InvalidDataFormat:
        return "InvalidDataFormat";
    case ESaveResult::NotEnoughItems:
        return "NotEnoughItems";
    case ESaveResult::NotEnoughSlots:
        return "NotEnoughSlots";
    case ESaveResult::InvalidSaveData:
        return "InvalidSaveData";
    case ESaveResult::FileStreamNotOpen:
        return "FileStreamNotOpen";
    case ESaveResult::FileStreamRemain:
        return "FileStreamRemain";
    case ESaveResult::UndefinedTag:
        return "UndefinedTag";
    default:
        return "Undefined";
    }
}
