#pragma once

#include <cstdint>
#include <string>
#include <vector>

using ItemID = int32_t;

struct ItemData
{
    ItemID ID;
    std::string Name;
    int32_t HealAmount;
    int32_t count;

public:
    ItemData(ItemID id, std::string name, int32_t healAmount, int32_t count)
        : ID(id), Name(name), HealAmount(healAmount), count(count) {};
};

ItemData *FindItemData(std::vector<ItemData> &itemList, const std::string &itemName);