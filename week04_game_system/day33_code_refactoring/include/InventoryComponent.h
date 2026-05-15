#pragma once

#include <vector>
#include <unordered_map>
#include <functional>

#include "ItemType.h"
#include "SaveData.h"

enum class EInventoryResult
{
    Success,
    InvalidItemID,
    InvalidCount,
    NotEnoughItems,
    NotEnoughSlots,
    InvalidItemData,
};

const char *ToString(EInventoryResult result);

class InventoryComponent
{
public:
    using AddedCallback = std::function<void(itemID itemId, itemCount count)>;
    using RemovedCallback = std::function<void(itemID itemId, itemCount count)>;

public:
    InventoryComponent();
    void AddItemData(const ItemData &itemData);
    EInventoryResult AddItem(itemID itemId, itemCount count);
    EInventoryResult RemoveItem(itemID itemId, itemCount count);
    bool CanAddItem(itemID itemId, itemCount count) const;
    itemCount GetTotalItemCount(itemID itemId) const;

    // callback funcs start
    void SetOnAdded(const AddedCallback &callback);
    size_t AddOnAdded(const AddedCallback &callback);
    void RemoveOnAdded(size_t handle);
    void SetOnRemoved(const RemovedCallback &callback);
    size_t AddOnRemoved(const RemovedCallback &callback);
    void RemoveOnRemoved(size_t handle);
    // callback funcs end

    void PrintInventory() const;

    InventorySaveData MakeSaveData() const;
    EInventoryResult LoadFromSaveData(const InventorySaveData &saveData);

private:
    EInventoryResult CanAddItemToSlots(const std::vector<InventorySlot> &slots, itemID itemId, itemCount count) const;
    EInventoryResult AddItemToSlotNoNotify(std::vector<InventorySlot> &slots, itemID itemId, itemCount count);
    const ItemData *FindItemData(itemID itemId) const;
    InventorySlot *FindSlot(itemID itemId);
    const InventorySlot *FindSlot(itemID itemId) const;

    // callback funcs start
    void NotifyAdded(itemID itemId, itemCount count);
    void NotifyRemoved(itemID itemId, itemCount count);
    // callback funcs end

private:
    std::unordered_map<itemID, ItemData> mItemDatabase;
    std::vector<InventorySlot> mSlots;
    int32_t mMaxSlotCount = 20;

    std::vector<AddedCallback> mOnAddedCallbacks;
    std::vector<RemovedCallback> mOnRemovedCallbacks;
};