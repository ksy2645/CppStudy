#pragma once

#include <string>
#include <cstdint>
#include <vector>
#include <unordered_map>

using ItemId = int32_t;
using ItemName = std::string;

struct ItemData
{
    ItemId ID;
    std::string Name;
    int32_t Count;

    ItemData(ItemId id, const std::string &name, int32_t count)
        : ID(id), Name(name), Count(count)
    {
    }
};

void PrintItemDataInVector(const std::vector<ItemData> &itemVector);
void PrintItemDataInUnorderedMap(const std::unordered_map<ItemId, ItemData> &itemUnorderedMap);
const ItemData *FindItemData(ItemId id, const std::unordered_map<ItemId, ItemData> &itemUnorderedMap);