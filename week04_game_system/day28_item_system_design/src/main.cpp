#include "InventoryComponent.h"

int main()
{
    ItemData potion(1001, "Portion", EItemType::Consumable, 10, 0);
    ItemData sword(2001, "Sword", EItemType::Weapon, 1, 0);
    ItemData ironOre(3001, "Iron Ore", EItemType::Material, 99, 0);

    InventoryComponent inventoryComp;
    inventoryComp.AddItemData(potion);
    inventoryComp.AddItemData(sword);
    inventoryComp.AddItemData(ironOre);

    inventoryComp.AddItem(potion.Id, 3);
    inventoryComp.AddItem(ironOre.Id, 120);
    inventoryComp.AddItem(sword.Id, 3);

    inventoryComp.PrintInventory();

    inventoryComp.RemoveItem(ironOre.Id, 120);
    inventoryComp.RemoveItem(potion.Id, 4);

    inventoryComp.PrintInventory();

    inventoryComp.AddItem(4001, 3);
    return 0;
}