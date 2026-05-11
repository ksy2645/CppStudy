#include <iostream>
#include "Character.h"

int main()
{
    Character player("Knight", 40, 40, Vector2(), 5.f);

    ItemData potion(1001, "Health Potion", EItemType::Consumable, 10, 0);
    ItemData sword(2001, "Sword", EItemType::Weapon, 1, 0);
    ItemData ironOre(3001, "Iron Ore", EItemType::Material, 99, 0);

    player.GetInventory().AddItemData(potion);
    player.GetInventory().AddItemData(ironOre);

    player.GetInventory().AddItem(1001, 5);
    player.GetInventory().AddItem(3001, 120);

    player.PrintStatus();
    player.GetInventory().PrintInventory();

    std::cout << "===============\n";
    player.TakeDamage(30);
    player.PrintStatus();

    player.TakeHeal(10);
    player.PrintStatus();

    std::cout << "===============\n";
    Vector2 targetPos(5.f, 7.f);
    player.Move(targetPos, 0.25f);
    player.PrintStatus();

    return 0;
}