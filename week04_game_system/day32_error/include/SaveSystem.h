#pragma once

#include <fstream>
#include <string>

#include "SaveData.h"

constexpr const char *SAVE_DATA_PATH_INVEN = "../save/inventory_save.txt";
constexpr const char *SAVE_DATA_PATH_PLAYER = "../save/player_save.txt";
constexpr int32_t SAVE_DATA_VERSION = 1;

enum class ESaveResult
{
    Success,
    InvalidItemID,
    InvalidItemCount,
    InvalidDataFormat,
    NotEnoughItems,
    NotEnoughSlots,
    InvalidSaveData,
    FileStreamNotOpen,
    FileStreamRemain,
    UndefinedTag
};

class SaveSystem
{
public:
    ESaveResult SaveInventoryToFile(const InventorySaveData &saveData);
    ESaveResult LoadInventoryFromFile(InventorySaveData &outSaveData);
    ESaveResult SavePlayerToFile(const PlayerSaveData &saveData);
    ESaveResult LoadPlayerFromFile(PlayerSaveData &outSaveData);

    const std::string &GetLastError() const;

private:
    ESaveResult ReadInventorySlot(std::ifstream &inFile, InventorySlotSaveData &outSaveSlotData);
    ESaveResult WriteInventorySlot(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData);
    ESaveResult WriteInventorySlotWithTag(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData);

private:
    std::string mLastError;
};
