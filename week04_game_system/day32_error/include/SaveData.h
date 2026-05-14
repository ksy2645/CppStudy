#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include "ItemType.h"

struct InventorySlotSaveData
{
    itemID Id = 0;
    itemCount Count = 0;
};

struct InventorySaveData
{
    std::vector<InventorySlotSaveData> Slots;
};

struct PlayerSaveData
{
    int32_t Version = 0;
    std::string PlayerName;
    InventorySaveData Inventory;
};
