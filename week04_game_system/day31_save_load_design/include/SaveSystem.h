#pragma once

#include <fstream>

#include "SaveData.h"

constexpr const char *SAVE_DATA_PATH_INVEN = "../save/inventory_save.txt";
constexpr const char *SAVE_DATA_PATH_PLAYER = "../save/player_save.txt";
constexpr int32_t SAVE_DATA_VERSION = 1;

class SaveSystem
{
public:
    bool SaveInventoryToFile(const InventorySaveData &saveData);
    bool LoadInventoryFromFile(InventorySaveData &outSaveData);
    bool SavePlayerToFile(const PlayerSaveData &saveData);
    bool LoadPlayerFromFile(PlayerSaveData &outSaveData);

private:
    bool ReadInventorySlot(std::ifstream &inFile, InventorySlotSaveData &outSaveSlotData);
    bool WriteInventorySlot(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData);
    bool WriteInventorySlotWithTag(std::ofstream &outFile, const InventorySlotSaveData &saveSlotData);
};
