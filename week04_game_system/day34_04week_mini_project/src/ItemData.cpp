#include "ItemData.h"

#include <cassert>
#include <iostream>

const char *ToString(EItemType type)
{
    switch (type)
    {
    case EItemType::None:
        return "None";
    case EItemType::Weapon:
        return "Weapon";
    case EItemType::Armor:
        return "Armor";
    case EItemType::Consumable:
        return "Consumable";
    case EItemType::Material:
        return "Material";
    default:
        return "Undefined";
    }
}

ItemData::ItemData(int32_t id, int32_t maxStack, const std::string &name, EItemType type, int32_t attackDamage, int32_t healAmount)
    : Id(id), MaxStack(maxStack), Name(name), Type(type), AttackDamage(attackDamage), HealAmount(healAmount)
{
    assert(0 < id);

    if (MaxStack <= 0)
    {
        MaxStack = 1;
    }

    if (Type < static_cast<EItemType>(0) || EItemType::Count <= Type)
    {
        std::cout << "Out of range type. " << static_cast<int32_t>(Type) << '\n';
    }

    if (AttackDamage < 0)
    {
        AttackDamage = 0;
    }

    if (HealAmount < 0)
    {
        HealAmount = 0;
    }
}
