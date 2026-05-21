#include "InventoryComponent.h"

#include <cassert>
#include <utility>
#include <iostream>

InventoryComponent::InventoryComponent(int32_t maxSlotCount)
    : mMaxSlotCount(maxSlotCount)
{
    if (mMaxSlotCount <= 0)
    {
        mMaxSlotCount = 1;
    }
}

void InventoryComponent::AddItemData(const ItemData &itemData)
{
    if (nullptr != FindItemData(itemData.Id))
    {
        return;
    }

    mItemDataBase.emplace(itemData.Id, itemData);
}

InventoryResult InventoryComponent::AddItem(int32_t id, int32_t count)
{
    const InventoryResult rv = AddItemToSlots(mSlots, mMaxSlotCount, id, count);
    if (false == rv.IsSuccess())
    {
        return rv;
    }

    NotifyOnAddedItem(id, count);

    return Success();
}

InventoryResult InventoryComponent::AddItemToSlots(std::vector<InvenSlot> &outSlots, int32_t maxSlotCount, int32_t id, int32_t count)
{
    const InventoryResult rv = CanAddItemToSlots(outSlots, maxSlotCount, id, count);
    if (false == rv.IsSuccess())
    {
        return rv;
    }

    const ItemData *itemData = FindItemData(id);
    if (nullptr == itemData)
    {
        return Fail(EInvenErr::InvalidItemData, "Add Item Fail : invalid ItemData.");
    }

    int32_t remainCount = count;
    for (InvenSlot &slot : outSlots)
    {
        if (slot.Id != id)
        {
            continue;
        }

        if (slot.Count == itemData->MaxStack)
        {
            continue;
        }

        int32_t diff = itemData->MaxStack - slot.Count;
        if (diff < remainCount)
        {
            slot.Count = itemData->MaxStack;
            remainCount -= diff;
        }
        else
        {
            slot.Count += remainCount;
            remainCount = 0;
        }
    }

    if (0 < remainCount)
    {
        size_t loopCount = remainCount / itemData->MaxStack;
        if (remainCount % itemData->MaxStack)
        {
            ++loopCount;
        }

        for (size_t ii = 0; ii < loopCount; ++ii)
        {
            if (itemData->MaxStack <= remainCount)
            {
                outSlots.push_back(InvenSlot(id, itemData->MaxStack));
                remainCount -= itemData->MaxStack;
            }
            else
            {
                outSlots.push_back(InvenSlot(id, remainCount));
                remainCount = 0;
            }
        }
    }
    return Success();
}

InventoryResult InventoryComponent::RemoveItem(int32_t id, int32_t count)
{
    const InventoryResult rv = CanRemoveItem(id, count);
    if (false == rv.IsSuccess())
    {
        return rv;
    }

    const ItemData *itemData = FindItemData(id);
    if (nullptr == itemData)
    {
        return Fail(EInvenErr::InvalidItemData, "Remove Item Fail : invalid ItemData.");
    }

    int32_t remainCount = count;
    for (size_t ii = mSlots.size(); 0 < ii && 0 < remainCount; --ii)
    {
        const size_t index = ii - 1;
        if (mSlots[index].Id != id)
        {
            continue;
        }

        if (mSlots[index].Count <= remainCount)
        {
            remainCount -= mSlots[index].Count;
            mSlots.erase(mSlots.begin() + index);
        }
        else
        {
            mSlots[index].Count -= remainCount;
            remainCount = 0;
        }

        if (0 == remainCount)
        {
            break;
        }
    }

    NotifyOnRemovedItem(id, count);

    return Success();
}

InventoryResult InventoryComponent::CanAddItem(int32_t id, int32_t count) const
{
    return CanAddItemToSlots(mSlots, mMaxSlotCount, id, count);
}

InventoryResult InventoryComponent::CanRemoveItem(int32_t id, int32_t count) const
{
    if (id <= 0)
    {
        return Fail(EInvenErr::InvalidID, "Remove Item Fail: invalid item id.");
    }

    if (count <= 0)
    {
        return Fail(EInvenErr::InvalidCount, "Remove Item Fail: invalid item count.");
    }

    const ItemData *itemData = FindItemData(id);
    if (nullptr == itemData)
    {
        return Fail(EInvenErr::InvalidItemData, "Remove Item Fail: invalid ItemData.");
    }

    if (GetItemCount(id) < count)
    {
        return Fail(EInvenErr::NotEnoughCount, "Remove Item Fail: not enough item count.");
    }

    return Success();
}

int32_t InventoryComponent::GetItemCount(int32_t id) const
{
    int32_t rv = 0;
    for (const InvenSlot &slot : mSlots)
    {
        if (slot.Id != id)
        {
            continue;
        }

        rv += slot.Count;
    }

    return rv;
}

InventoryResult InventoryComponent::CanAddItemToSlots(const std::vector<InvenSlot> &slots, int32_t maxSlotCount, int32_t id, int32_t count) const
{
    if (id <= 0)
    {
        return Fail(EInvenErr::InvalidID, "Add Item Fail: invalid item id.");
    }

    if (count <= 0)
    {
        return Fail(EInvenErr::InvalidCount, "Add Item Fail: invalid item count.");
    }

    const ItemData *itemData = FindItemData(id);
    if (nullptr == itemData)
    {
        return Fail(EInvenErr::InvalidItemData, "Add Item Fail: invalid ItemData.");
    }

    int32_t remainCount = count;
    for (const InvenSlot &slot : slots)
    {
        if (slot.Id != id)
        {
            continue;
        }

        if (slot.Count == itemData->MaxStack)
        {
            continue;
        }

        const int32_t diff = itemData->MaxStack - slot.Count;
        if (diff < remainCount)
        {
            remainCount -= diff;
        }
        else
        {
            remainCount = 0;
        }
    }

    if (0 < remainCount)
    {
        size_t loopCount = remainCount / itemData->MaxStack;
        if (remainCount % itemData->MaxStack)
        {
            ++loopCount;
        }

        if (maxSlotCount < slots.size() + loopCount)
        {
            return Fail(EInvenErr::NotEnoughSlot, ToString(EInvenErr::NotEnoughSlot));
        }
    }

    return Success();
}

InventoryResult InventoryComponent::Fail(EInvenErr errEnum, const std::string &errStr) const
{
    return InventoryResult{errEnum, errStr};
}

InventoryResult InventoryComponent::Success() const
{
    return InventoryResult{EInvenErr::Success, ""};
}

void InventoryComponent::NotifyOnAddedItem(int32_t id, int32_t count)
{
    for (const AddedItemCallback &callback : mOnAddedItemCallbacks)
    {
        if (callback)
        {
            callback(id, count);
        }
    }
}

void InventoryComponent::NotifyOnRemovedItem(int32_t id, int32_t count)
{
    for (const RemovedItemCallback &callback : mOnRemovedItemCallbacks)
    {
        if (callback)
        {
            callback(id, count);
        }
    }
}

const ItemData *InventoryComponent::FindItemData(int32_t id) const
{
    std::unordered_map<int32_t, ItemData>::const_iterator iter = mItemDataBase.find(id);
    if (iter == mItemDataBase.end())
    {
        return nullptr;
    }

    return &iter->second;
}

InvenSaveData InventoryComponent::MakeSaveData() const
{
    InvenSaveData saveData;
    saveData.MaxSlotCount = mMaxSlotCount;
    for (const InvenSlot &slot : mSlots)
    {
        saveData.Slots.emplace_back(slot.Id, slot.Count);
    }
    return saveData;
}

InventoryResult InventoryComponent::LoadFromSaveData(const InvenSaveData &saveData)
{
    int32_t maxSlotCount = saveData.MaxSlotCount;
    std::vector<InvenSlot> newSlots;
    for (const InvenSlotSaveData &slotSaveData : saveData.Slots)
    {
        const InventoryResult rv = CanAddItemToSlots(newSlots, maxSlotCount, slotSaveData.Id, slotSaveData.Count);
        if (false == rv.IsSuccess())
        {
            return rv;
        }

        AddItemToSlots(newSlots, maxSlotCount, slotSaveData.Id, slotSaveData.Count);
    }

    mMaxSlotCount = maxSlotCount;
    mSlots = std::move(newSlots);

    return Success();
}

void InventoryComponent::PrintAll() const
{
    std::cout << "===== Inventory Slot Info =====\n";
    for (const InvenSlot &slot : mSlots)
    {
        const ItemData *itemData = FindItemData(slot.Id);
        if (nullptr == itemData)
        {
            continue;
        }
        std::cout << itemData->Name << " " << slot.Count << '\n';
    }
    std::cout << "Slot Count: " << mSlots.size() << "/" << mMaxSlotCount << '\n';
}

int32_t InventoryComponent::AddOnAddedItem(const AddedItemCallback &callback)
{
    mOnAddedItemCallbacks.push_back(callback);
    return mOnAddedItemCallbacks.size() - 1;
}

void InventoryComponent::RemoveOnAddedItem(int32_t handle)
{
    if (handle < 0 || mOnAddedItemCallbacks.size() <= handle)
    {
        return;
    }
    mOnAddedItemCallbacks[handle] = nullptr;
}

int32_t InventoryComponent::AddOnRemovedItem(const RemovedItemCallback &callback)
{
    mOnRemovedItemCallbacks.push_back(callback);
    return mOnRemovedItemCallbacks.size() - 1;
}

void InventoryComponent::RemoveOnRemovedItem(int32_t handle)
{
    if (handle < 0 || mOnRemovedItemCallbacks.size() <= handle)
    {
        return;
    }
    mOnRemovedItemCallbacks[handle] = nullptr;
}

InvenSlot::InvenSlot(int32_t id, int32_t count)
    : Id(id), Count(count)
{
    assert(0 < Id);

    if (Count <= 0)
    {
        Count = 1;
    }
}

const char *ToString(EInvenErr errType)
{
    switch (errType)
    {
    case EInvenErr::Success:
        return "Success";
    case EInvenErr::InvalidID:
        return "InvalidID";
    case EInvenErr::InvalidCount:
        return "InvalidCount";
    case EInvenErr::InvalidItemData:
        return "InvalidItemData";
    case EInvenErr::NotEnoughCount:
        return "NotEnoughCount";
    case EInvenErr::NotEnoughSlot:
        return "NotEnoughSlot";
    default:
        return "Undefined";
    }
}
