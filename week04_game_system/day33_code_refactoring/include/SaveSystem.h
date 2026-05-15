#pragma once

#include <fstream>
#include <string>

#include "SaveData.h"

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

const char *ToString(ESaveResult result);

class SaveSystem
{
public:
    SaveSystem();
    SaveSystem(const std::string &playerPath, const std::string &invenPath);

    ESaveResult SaveInventoryToFileRaw(const InventorySaveData &saveData);
    ESaveResult LoadInventoryFromFileRaw(InventorySaveData &outSaveData);
    ESaveResult SavePlayerToFileTagged(const PlayerSaveData &saveData);
    ESaveResult LoadPlayerFromFileTagged(PlayerSaveData &outSaveData);

    const std::string &GetLastError() const;

private:
    ESaveResult ReadInventorySlotRaw(std::ifstream &inFile, InventorySlotSaveData &outSaveSlotData);
    ESaveResult WriteInventorySlotRaw(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData);
    ESaveResult WriteInventorySlotTagged(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData);

    ESaveResult Fail(ESaveResult result, const std::string &errStr);

private:
    std::string mLastError;
    std::string mInvenPath;
    std::string mPlayerPath;
};
