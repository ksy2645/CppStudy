#include "SaveSystem.h"

#include <iomanip>

// When saving strings, use std::quoted to save and load them.
// outFile << slotSaveData.Id << '\t' << slotSaveData.Count << '\t' << std::quoted(memo) << '\n';

ESaveResult SaveSystem::WriteInventorySlot(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData)
{
    const char splitter = '\t';
    if (!(outFile << saveSlotData.Id << splitter << saveSlotData.Count << '\n'))
    {
        return ESaveResult::InvalidDataFormat;
    }
    return ESaveResult::Success;
}

ESaveResult SaveSystem::ReadInventorySlot(std::ifstream &inFile, InventorySlotSaveData &outSaveSlotData)
{
    mLastError.clear();
    int64_t id = 0;
    int64_t count = 0;
    if (!(inFile >> id >> count))
    {
        mLastError = "Read failed: invalid data format.";
        return ESaveResult::InvalidDataFormat;
    }

    if (id <= 0)
    {
        mLastError = "Read failed: invalid id value.";
        return ESaveResult::InvalidItemID;
    }

    if (count <= 0)
    {
        mLastError = "Read failed: invalid count value.";
        return ESaveResult::InvalidItemCount;
    }

    outSaveSlotData.Id = static_cast<itemID>(id);
    outSaveSlotData.Count = static_cast<itemCount>(count);
    return ESaveResult::Success;
}

ESaveResult SaveSystem::SaveInventoryToFile(const InventorySaveData &saveData)
{
    mLastError.clear();
    std::ofstream outFile(SAVE_DATA_PATH_INVEN);
    if (false == outFile.is_open())
    {
        mLastError = "Save failed: Failed to open file stream.";
        return ESaveResult::FileStreamNotOpen;
    }

    for (const InventorySlotSaveData &slotSaveData : saveData.Slots)
    {
        const ESaveResult result = WriteInventorySlot(outFile, slotSaveData);
        if (ESaveResult::Success != result)
        {
            mLastError = "Save failed: invalid data format.";
            return result;
        }
    }

    return ESaveResult::Success;
}

ESaveResult SaveSystem::LoadInventoryFromFile(InventorySaveData &outSaveData)
{
    mLastError.clear();
    outSaveData.Slots.clear();

    std::ifstream inFile(SAVE_DATA_PATH_INVEN);
    if (false == inFile.is_open())
    {
        mLastError = "Load failed: Failed to open file stream.";
        return ESaveResult::FileStreamNotOpen;
    }

    InventorySlotSaveData saveSlotData;
    while (ESaveResult::Success == ReadInventorySlot(inFile, saveSlotData))
    {
        outSaveData.Slots.push_back(saveSlotData);
    }

    if (inFile.eof())
    {
        return ESaveResult::Success;
    }
    else
    {
        mLastError = "Load failed: Remain file stream.";
        return ESaveResult::FileStreamRemain;
    }
}

ESaveResult SaveSystem::WriteInventorySlotWithTag(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData)
{
    const char splitter = '\t';
    if (!(outFile << "Item\t" << saveSlotData.Id << splitter << saveSlotData.Count << '\n'))
    {
        return ESaveResult::InvalidDataFormat;
    }
    return ESaveResult::Success;
}

ESaveResult SaveSystem::SavePlayerToFile(const PlayerSaveData &saveData)
{
    mLastError.clear();
    std::ofstream outFile(SAVE_DATA_PATH_PLAYER);
    if (false == outFile.is_open())
    {
        mLastError = "Save failed: Failed to open file stream.";
        return ESaveResult::FileStreamNotOpen;
    }

    outFile << "Version\t" << SAVE_DATA_VERSION << '\n';
    outFile << "Player\t" << std::quoted(saveData.PlayerName) << '\n';
    for (const InventorySlotSaveData &slotSaveData : saveData.Inventory.Slots)
    {
        const ESaveResult result = WriteInventorySlotWithTag(outFile, slotSaveData);
        if (ESaveResult::Success != result)
        {
            mLastError = "Save failed: invalid data format.";
            return result;
        }
    }

    return ESaveResult::Success;
}

ESaveResult SaveSystem::LoadPlayerFromFile(PlayerSaveData &outSaveData)
{
    mLastError.clear();
    outSaveData.Inventory.Slots.clear();
    outSaveData.PlayerName.clear();
    outSaveData.Version = 0;

    std::ifstream inFile(SAVE_DATA_PATH_PLAYER);
    if (false == inFile.is_open())
    {
        mLastError = "Load failed: Failed to open file stream.";
        return ESaveResult::FileStreamNotOpen;
    }

    std::string tag;
    while (inFile >> tag)
    {
        if (tag == "Version")
        {
            if (!(inFile >> outSaveData.Version))
            {
                mLastError = "Read failed: invalid data format.";
                return ESaveResult::InvalidDataFormat;
            }
        }
        else if (tag == "Player")
        {
            if (!(inFile >> std::quoted(outSaveData.PlayerName)))
            {
                mLastError = "Read failed: invalid data format.";
                return ESaveResult::InvalidDataFormat;
            }
        }
        else if (tag == "Item")
        {
            InventorySlotSaveData slotSaveData;
            const ESaveResult result = ReadInventorySlot(inFile, slotSaveData);
            if (ESaveResult::Success != result)
            {
                mLastError = "Read failed: invalid data format.";
                return result;
            }

            outSaveData.Inventory.Slots.push_back(std::move(slotSaveData));
        }
        else
        {
            mLastError = "Read failed: Undefined Tag.";
            return ESaveResult::UndefinedTag;
        }
    }

    if (inFile.eof())
    {
        return ESaveResult::Success;
    }
    else
    {
        mLastError = "Load failed: Remain file stream.";
        return ESaveResult::FileStreamRemain;
    }
}

const std::string &SaveSystem::GetLastError() const
{
    return mLastError;
}
