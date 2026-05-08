#pragma once

#include <vector>
#include <unordered_map>
#include "ItemType.h"

class InventoryComponent
{
public:
    InventoryComponent();
    void AddItemData(const ItemData &itemData);
    bool AddItem(itemID itemId, itemCount count);
    bool RemoveItem(itemID itemId, itemCount count);
    bool CanAddItem(itemID itemId, itemCount count) const;
    itemCount GetTotalItemCount(itemID itemId) const;

    void PrintInventory() const;

private:
    const ItemData *FindItemData(itemID itemId) const;
    InventorySlot *FindSlot(itemID itemId);
    const InventorySlot *FindSlot(itemID itemId) const;

private:
    std::unordered_map<itemID, ItemData> mItemDatabase;
    std::vector<InventorySlot> mSlots;
    int32_t mMaxSlotCount = 20;
};