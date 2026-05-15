#include "ItemType.h"

ItemData::ItemData(itemID id,
                   std::string name,
                   EItemType type,
                   itemCount maxStack,
                   int32_t attackPower = 0)
    : Id(id),
      Name(name),
      Type(type),
      MaxStack(maxStack),
      AttackPower(attackPower)
{
    if (0 == MaxStack)
    {
        MaxStack = 1;
    }
}

InventorySlot::InventorySlot(itemID id, itemCount count)
    : Id(id), Count(count)
{
}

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
        return "None";
    }
}
