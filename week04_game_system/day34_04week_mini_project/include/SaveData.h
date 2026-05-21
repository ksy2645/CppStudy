#pragma once

#include <cstdint>
#include <vector>
#include <string>

struct InvenSlotSaveData
{
    int32_t Id = 0;
    int32_t Count = 0;
    InvenSlotSaveData() {};
    InvenSlotSaveData(int32_t id, int32_t count)
        : Id(id), Count(count)
    {
    }
};

struct InvenSaveData
{
    std::vector<InvenSlotSaveData> Slots;
    int32_t MaxSlotCount = 0;
};

// player data
struct PlayerSaveData
{
    std::string Name;
    int32_t AttackPower = 0;
    int32_t DefensePower = 0;
    int32_t HP = 0;
    int32_t MaxHP = 1;
    InvenSaveData Inventory;
};