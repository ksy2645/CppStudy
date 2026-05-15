#pragma once

#include <string>
#include <cstdint>

using itemID = uint32_t;
using itemCount = uint32_t;

enum class EItemType
{
    None,
    Weapon,
    Armor,
    Consumable,
    Material
};

const char *ToString(EItemType type);

struct ItemData
{
    itemID Id = 0;
    std::string Name;
    itemCount MaxStack = 1;
    int32_t AttackPower = 0;
    EItemType Type = EItemType::None;

    ItemData(itemID id,
             std::string name,
             EItemType type,
             itemCount maxStack,
             int32_t attackPower);
};

struct InventorySlot
{
    itemID Id = 0;
    itemCount Count = 0;

    InventorySlot(itemID id,
                  itemCount count);
};
