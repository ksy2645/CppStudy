#include "SaveSystem.h"

#include <iomanip>
#include <iostream>

// When saving strings, use std::quoted to save and load them.
// outFile << slotSaveData.Id << '\t' << slotSaveData.Count << '\t' << std::quoted(memo) << '\n';

bool SaveSystem::WriteInventorySlot(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData)
{
    const char splitter = '\t';
    return static_cast<bool>(outFile << saveSlotData.Id << splitter << saveSlotData.Count << '\n');
}

bool SaveSystem::ReadInventorySlot(std::ifstream &inFile, InventorySlotSaveData &outSaveSlotData)
{
    int64_t id = 0;
    int64_t count = 0;
    if (!(inFile >> id >> count))
    {
        return false;
    }

    if (id <= 0 || count <= 0)
    {
        return false;
    }

    outSaveSlotData.Id = static_cast<itemID>(id);
    outSaveSlotData.Count = static_cast<itemCount>(count);
    return true;
}

bool SaveSystem::SaveInventoryToFile(const InventorySaveData &saveData)
{
    std::ofstream outFile(SAVE_DATA_PATH_INVEN);
    if (false == outFile.is_open())
    {
        return false;
    }

    for (const InventorySlotSaveData &slotSaveData : saveData.Slots)
    {
        if (false == WriteInventorySlot(outFile, slotSaveData))
        {
            return false;
        }
    }

    return true;
}

bool SaveSystem::LoadInventoryFromFile(InventorySaveData &outSaveData)
{
    outSaveData.Slots.clear();

    std::ifstream inFile(SAVE_DATA_PATH_INVEN);
    if (false == inFile.is_open())
    {
        return false;
    }

    InventorySlotSaveData saveSlotData;
    while (ReadInventorySlot(inFile, saveSlotData))
    {
        outSaveData.Slots.push_back(saveSlotData);
    }

    return inFile.eof();
}

bool SaveSystem::WriteInventorySlotWithTag(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData)
{
    const char splitter = '\t';
    return static_cast<bool>(outFile << "Item\t" << saveSlotData.Id << splitter << saveSlotData.Count << '\n');
}

bool SaveSystem::SavePlayerToFile(const PlayerSaveData &saveData)
{
    std::ofstream outFile(SAVE_DATA_PATH_PLAYER);
    if (false == outFile.is_open())
    {
        return false;
    }

    outFile << "Version\t" << SAVE_DATA_VERSION << '\n';
    outFile << "Player\t" << std::quoted(saveData.PlayerName) << '\n';
    for (const InventorySlotSaveData &slotSaveData : saveData.Inventory.Slots)
    {
        if (false == WriteInventorySlotWithTag(outFile, slotSaveData))
        {
            return false;
        }
    }

    return true;
}

bool SaveSystem::LoadPlayerFromFile(PlayerSaveData &outSaveData)
{
    outSaveData.Inventory.Slots.clear();
    outSaveData.PlayerName.clear();
    outSaveData.Version = 0;

    std::ifstream inFile(SAVE_DATA_PATH_PLAYER);
    if (false == inFile.is_open())
    {
        return false;
    }

    std::string tag;
    while (inFile >> tag)
    {
        if (tag == "Version")
        {
            if (!(inFile >> outSaveData.Version))
            {
                return false;
            }
        }
        else if (tag == "Player")
        {
            if (!(inFile >> std::quoted(outSaveData.PlayerName)))
            {
                return false;
            }
        }
        else if (tag == "Item")
        {
            InventorySlotSaveData slotSaveData;
            if (false == ReadInventorySlot(inFile, slotSaveData))
            {
                return false;
            }

            outSaveData.Inventory.Slots.push_back(std::move(slotSaveData));
        }
        else
        {
            std::cout << "Undefined Tag.\n";
            return false;
        }
    }

    return inFile.eof();
}