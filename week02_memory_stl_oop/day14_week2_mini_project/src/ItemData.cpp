#include "ItemData.h"

ItemData *FindItemData(std::vector<ItemData> &itemList, const std::string &itemName)
{
    for (ItemData &itemData : itemList)
    {
        if (itemData.Name.compare(itemName) == 0)
        {
            return &itemData;
        }
    }

    return nullptr;
}