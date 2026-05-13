#include "InventoryComponent.h"

#include <iostream>
#include <utility>

InventoryComponent::InventoryComponent()
{
    mSlots.reserve(mMaxSlotCount);
}

void InventoryComponent::AddItemData(const ItemData &itemData)
{
    if (itemData.Id <= 0)
    {
        return;
    }

    std::unordered_map<itemID, ItemData>::iterator findIter = mItemDatabase.find(itemData.Id);
    if (findIter != mItemDatabase.end())
    {
        std::cout << "Duplicate item Id: " << itemData.Id << '\n';
        return;
    }

    mItemDatabase.emplace(itemData.Id, itemData);
}

bool InventoryComponent::AddItem(itemID itemId, itemCount count)
{
    const ItemData *itemData = FindItemData(itemId);
    if (nullptr == itemData)
    {
        std::cout << "This is a non-existent item. [itemId]: " << itemId << '\n';
        return false;
    }

    if (false == CanAddItem(itemId, count))
    {
        std::cout << "There are not enough inventory slots. [itemId]: " << itemId << '\n';
        return false;
    }

    itemCount remainCount = count;
    for (InventorySlot &slot : mSlots)
    {
        if (slot.Id != itemId)
        {
            continue;
        }

        const itemCount paddingCount = itemData->MaxStack - slot.Count;
        if (paddingCount < remainCount)
        {
            slot.Count = itemData->MaxStack;
            remainCount -= paddingCount;
        }
        else
        {
            slot.Count += remainCount;
            remainCount = 0;
        }
    }

    if (0 < remainCount)
    {
        size_t loopCount = static_cast<size_t>(remainCount / itemData->MaxStack);
        if (0 < remainCount % itemData->MaxStack)
        {
            ++loopCount;
        }

        for (size_t ii = 0; ii < loopCount; ++ii)
        {
            if (itemData->MaxStack <= remainCount)
            {
                mSlots.push_back(InventorySlot(itemId, itemData->MaxStack));
                remainCount -= itemData->MaxStack;
            }
            else if (0 < remainCount)
            {
                mSlots.push_back(InventorySlot(itemId, remainCount));
                remainCount = 0;
            }
        }
    }

    NotifyAdded(itemId, count);

    return true;
}

bool InventoryComponent::RemoveItem(itemID itemId, itemCount count)
{
    if (0 == count)
    {
        return false;
    }

    const ItemData *itemData = FindItemData(itemId);
    if (nullptr == itemData)
    {
        return false;
    }

    if (GetTotalItemCount(itemId) < count)
    {
        std::cout << "There are not enough items to remove. [itemId]: " << itemId << '\n';
        return false;
    }

    itemCount remainCount = count;
    // std::vector<InventorySlot>::iterator iter = mSlots.begin();
    // while (iter != mSlots.end())
    // {
    //     if (iter->Id != itemId)
    //     {
    //         ++iter;
    //         continue;
    //     }

    //     if (iter->Count <= remainCount)
    //     {
    //         remainCount -= iter->Count;
    //         iter = mSlots.erase(iter);
    //     }
    //     else
    //     {
    //         iter->Count -= remainCount;
    //         ++iter;
    //     }
    // }

    for (size_t ii = mSlots.size(); 0 < ii && 0 < remainCount; --ii)
    {
        size_t index = ii - 1;
        InventorySlot &slot = mSlots[index];
        if (slot.Id != itemId)
        {
            continue;
        }

        if (slot.Count <= remainCount)
        {
            remainCount -= slot.Count;
            mSlots.erase(mSlots.begin() + index);
        }
        else
        {
            slot.Count -= remainCount;
        }

        if (0 == remainCount)
        {
            break;
        }
    }

    NotifyRemoved(itemId, count);

    return true;
}

bool InventoryComponent::CanAddItem(itemID itemId, itemCount count) const
{
    if (0 == count)
    {
        return false;
    }

    const ItemData *itemData = FindItemData(itemId);
    if (nullptr == itemData)
    {
        return false;
    }

    size_t tmpSize = mSlots.size();
    itemCount remainCount = count;
    for (const InventorySlot &slot : mSlots)
    {
        if (slot.Id != itemId)
        {
            continue;
        }

        const itemCount paddingCount = itemData->MaxStack - slot.Count;
        if (paddingCount < remainCount)
        {
            remainCount -= paddingCount;
        }
        else
        {
            remainCount = 0;
        }
    }

    if (0 < remainCount)
    {
        size_t loopCount = static_cast<size_t>(remainCount / itemData->MaxStack);
        if (0 < remainCount % itemData->MaxStack)
        {
            ++loopCount;
        }

        if (mMaxSlotCount <= mSlots.size() + loopCount)
        {
            return false;
        }
    }

    return true;
}

itemCount InventoryComponent::GetTotalItemCount(itemID itemId) const
{
    const ItemData *itemData = FindItemData(itemId);
    if (nullptr == itemData)
    {
        return 0;
    }

    itemCount rv = 0;
    for (const InventorySlot &slot : mSlots)
    {
        if (slot.Id != itemId)
        {
            continue;
        }

        rv += slot.Count;
    }

    return rv;
}

void InventoryComponent::SetOnAdded(const AddedCallback &callback)
{
    mOnAddedCallbacks.clear();
    mOnAddedCallbacks.push_back(callback);
}

size_t InventoryComponent::AddOnAdded(const AddedCallback &callback)
{
    mOnAddedCallbacks.push_back(callback);
    return mOnAddedCallbacks.size() - 1;
}

void InventoryComponent::RemoveOnAdded(size_t handle)
{
    if (mOnAddedCallbacks.size() <= handle)
    {
        return;
    }

    mOnAddedCallbacks[handle] = nullptr;
}

void InventoryComponent::SetOnRemoved(const RemovedCallback &callback)
{
    mOnRemovedCallbacks.clear();
    mOnRemovedCallbacks.push_back(callback);
}

size_t InventoryComponent::AddOnRemoved(const RemovedCallback &callback)
{
    mOnRemovedCallbacks.push_back(callback);
    return mOnRemovedCallbacks.size() - 1;
}

void InventoryComponent::RemoveOnRemoved(size_t handle)
{
    if (mOnRemovedCallbacks.size() <= handle)
    {
        return;
    }

    mOnRemovedCallbacks[handle] = nullptr;
}

void InventoryComponent::PrintInventory() const
{
    const size_t slotSize = mSlots.size();
    for (size_t ii = 0; ii < slotSize; ++ii)
    {
        const InventorySlot &slot = mSlots[ii];
        const ItemData *itemData = FindItemData(slot.Id);
        if (nullptr == itemData)
        {
            continue;
        }
        std::cout << "[" << ii << "]" << " \"" << itemData->Name << "\" itemType: " << ToString(itemData->Type) << ", count: " << slot.Count << '\n';
    }
}

InventorySaveData InventoryComponent::MakeSaveData() const
{
    InventorySaveData saveData;
    for (const InventorySlot &slot : mSlots)
    {
        if (0 == slot.Id || 0 == slot.Count)
        {
            continue;
        }
        InventorySlotSaveData slotSaveData;
        slotSaveData.Id = slot.Id;
        slotSaveData.Count = slot.Count;
        saveData.Slots.push_back(slotSaveData);
    }

    return saveData;
}

bool InventoryComponent::LoadFromSaveData(const InventorySaveData &saveData)
{
    std::vector<InventorySlot> oldSlots = mSlots;
    mSlots.clear();
    for (const InventorySlotSaveData &slotSaveData : saveData.Slots)
    {
        if (0 == slotSaveData.Id || 0 == slotSaveData.Count)
        {
            mSlots = std::move(oldSlots);
            return false;
        }

        if (false == AddItem(slotSaveData.Id, slotSaveData.Count))
        {
            mSlots = std::move(oldSlots);
            return false;
        }
    }

    return true;
}

const ItemData *InventoryComponent::FindItemData(itemID itemId) const
{
    std::unordered_map<itemID, ItemData>::const_iterator findIter = mItemDatabase.find(itemId);
    if (findIter == mItemDatabase.end())
    {
        return nullptr;
    }
    return &findIter->second;
}

InventorySlot *InventoryComponent::FindSlot(itemID itemId)
{
    for (InventorySlot &slot : mSlots)
    {
        if (slot.Id == itemId)
        {
            return &slot;
        }
    }
    return nullptr;
}

const InventorySlot *InventoryComponent::FindSlot(itemID itemId) const
{
    for (const InventorySlot &slot : mSlots)
    {
        if (slot.Id == itemId)
        {
            return &slot;
        }
    }
    return nullptr;
}

void InventoryComponent::NotifyAdded(itemID itemId, itemCount count)
{
    for (const AddedCallback &callback : mOnAddedCallbacks)
    {
        if (callback)
        {
            callback(itemId, count);
        }
    }
}

void InventoryComponent::NotifyRemoved(itemID itemId, itemCount count)
{
    for (const RemovedCallback &callback : mOnRemovedCallbacks)
    {
        if (callback)
        {
            callback(itemId, count);
        }
    }
}
