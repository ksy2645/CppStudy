#include <iostream>

#include "InventoryPractice.h"

void PrintItemDataInVector(const std::vector<ItemData> &itemVector)
{
    for (size_t ii = 0; ii < itemVector.size(); ++ii)
    {
        std::cout << "Item Name: " << itemVector[ii].Name << '\n';
    }
}

void PrintItemDataInUnorderedMap(const std::unordered_map<ItemId, ItemData> &itemUnorderedMap)
{
    // for (std::unordered_map<ItemId, ItemData>::const_iterator iter = itemUnorderedMap.begin();; ++iter)
    // {
    //     if (iter == itemUnorderedMap.end())
    //     {
    //         break;
    //     }
    //     std::cout << "Item Name: " << iter->second.Name << '\n';
    // }
    std::unordered_map<ItemId, ItemData>::const_iterator iter = itemUnorderedMap.begin();
    while (iter != itemUnorderedMap.end())
    {
        std::cout << "Item Name: " << iter->second.Name << '\n';
        iter++;
    }
}

const ItemData *FindItemData(ItemId id, const std::unordered_map<ItemId, ItemData> &itemUnorderedMap)
{
    if (id <= 0)
    {
        return nullptr;
    }

    std::unordered_map<ItemId, ItemData>::const_iterator findItor = itemUnorderedMap.find(id);
    if (findItor == itemUnorderedMap.end())
    {
        return nullptr;
    }

    return &findItor->second;
}