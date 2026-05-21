#pragma once

#include <cstdint>
#include <vector>
#include <unordered_map>
#include <functional>

#include "ItemData.h"
#include "SaveData.h"

enum class EInvenErr
{
    Success,
    InvalidID,
    InvalidCount,
    InvalidItemData,
    NotEnoughCount,
    NotEnoughSlot
};
const char *ToString(EInvenErr errType);

struct InventoryResult
{
    EInvenErr ErrCode = EInvenErr::Success;
    std::string Message;
    bool IsSuccess() const { return EInvenErr::Success == ErrCode; }
};

class InventoryComponent
{
public:
    using AddedItemCallback = std::function<void(int32_t id, int32_t count)>;
    using RemovedItemCallback = std::function<void(int32_t id, int32_t count)>;

public:
    InventoryComponent(int32_t maxSlotCount);

    void AddItemData(const ItemData &itemData);
    InventoryResult AddItem(int32_t id, int32_t count);
    InventoryResult RemoveItem(int32_t id, int32_t count);
    InventoryResult CanAddItem(int32_t id, int32_t count) const;
    InventoryResult CanRemoveItem(int32_t id, int32_t count) const;
    int32_t GetItemCount(int32_t id) const;

    InvenSaveData MakeSaveData() const;
    InventoryResult LoadFromSaveData(const InvenSaveData &saveData);
    void PrintAll() const;

    // callbacks
    int32_t AddOnAddedItem(const AddedItemCallback &callback);
    void RemoveOnAddedItem(int32_t handle);
    int32_t AddOnRemovedItem(const RemovedItemCallback &callback);
    void RemoveOnRemovedItem(int32_t handle);
    //

    const ItemData *FindItemData(int32_t id) const;

private:
    InventoryResult AddItemToSlots(std::vector<InvenSlot> &outSlots, int32_t maxSlotCount, int32_t id, int32_t count);
    InventoryResult CanAddItemToSlots(const std::vector<InvenSlot> &slots, int32_t maxSlotCount, int32_t id, int32_t count) const;
    InventoryResult Fail(EInvenErr errEnum, const std::string &errStr) const;
    InventoryResult Success() const;

    // callbacks
    void NotifyOnAddedItem(int32_t id, int32_t count);
    void NotifyOnRemovedItem(int32_t id, int32_t count);
    //

private:
    std::unordered_map<int32_t, ItemData> mItemDataBase;
    std::vector<InvenSlot> mSlots;
    int32_t mMaxSlotCount = 10;

    std::vector<AddedItemCallback> mOnAddedItemCallbacks;
    std::vector<RemovedItemCallback> mOnRemovedItemCallbacks;
};