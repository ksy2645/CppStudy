#pragma once

#include <cstdint>
#include <string>

enum class EItemType
{
    None,
    Weapon,
    Armor,
    Consumable,
    Material,

    Count
};
const char *ToString(EItemType type);

struct ItemData
{
    int32_t Id;
    int32_t MaxStack;
    std::string Name;
    EItemType Type;

    int32_t AttackDamage;
    int32_t HealAmount;

    ItemData(int32_t id,
             int32_t maxStack,
             const std::string &name,
             EItemType type,
             int32_t attackDamage,
             int32_t healAmount);
};

struct InvenSlot
{
    int32_t Id;
    int32_t Count;

    InvenSlot(int32_t id, int32_t count);
};
