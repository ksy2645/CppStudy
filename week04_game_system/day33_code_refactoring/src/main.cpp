#include <iostream>
#include <iomanip>
#include <fstream>
#include <utility>
#include <cstdint>

#include "SaveSystem.h"
#include "InventoryComponent.h"

PlayerSaveData MakePlayerSaveData(const InventoryComponent &inventory, const std::string &playerName)
{
    PlayerSaveData playerData;
    playerData.Inventory = inventory.MakeSaveData();
    playerData.PlayerName = playerName;

    return playerData;
}

void TestSaveInvenSlots(SaveSystem &saveSystem)
{
    std::cout << "##### TestSaveInvenSlots #####\n";
    InventoryComponent inventory;
    ItemData potion(1001, "Health Potion", EItemType::Consumable, 10, 0);
    ItemData sword(2001, "Sword", EItemType::Weapon, 1, 0);
    ItemData ironOre(3001, "Iron Ore", EItemType::Material, 99, 0);

    inventory.AddItemData(potion);
    inventory.AddItemData(sword);
    inventory.AddItemData(ironOre);

    inventory.AddItem(potion.Id, 5);
    inventory.AddItem(ironOre.Id, 120);
    inventory.AddItem(sword.Id, 3);

    inventory.RemoveItem(ironOre.Id, 115);
    inventory.RemoveItem(potion.Id, 4);

    inventory.PrintInventory();

    const InventorySaveData invenSaveData = inventory.MakeSaveData();
    if (ESaveResult::Success != saveSystem.SaveInventoryToFileRaw(invenSaveData))
    {
        std::cout << saveSystem.GetLastError() << '\n';
        return;
    }
    else
    {
        std::cout << "Save succeeded to save file.\n";
    }
}

void TestLoadInvenSlots(SaveSystem &saveSystem)
{
    std::cout << "##### TestLoadInvenSlots #####\n";
    InventorySaveData invenSaveData;
    if (ESaveResult::Success != saveSystem.LoadInventoryFromFileRaw(invenSaveData))
    {
        std::cout << saveSystem.GetLastError() << '\n';
        return;
    }
    else
    {
        std::cout << "Load Succeeded to load file.\n";
    }

    InventoryComponent inventory;
    ItemData potion(1001, "Health Potion", EItemType::Consumable, 10, 0);
    ItemData sword(2001, "Sword", EItemType::Weapon, 1, 0);
    ItemData ironOre(3001, "Iron Ore", EItemType::Material, 99, 0);

    inventory.AddItemData(potion);
    inventory.AddItemData(sword);
    inventory.AddItemData(ironOre);

    if (EInventoryResult::Success != inventory.LoadFromSaveData(invenSaveData))
    {
        std::cout << saveSystem.GetLastError() << '\n';
        return;
    }
    inventory.PrintInventory();
}

void TestSavePlayerData(SaveSystem &saveSystem)
{
    std::cout << "##### TestSavePlayerData #####\n";
    const std::string playerName = "KIM";
    std::cout << "Player Name: " << playerName << '\n';

    InventoryComponent inventory;
    ItemData potion(1001, "Health Potion", EItemType::Consumable, 10, 0);
    ItemData sword(2001, "Sword", EItemType::Weapon, 1, 0);
    ItemData ironOre(3001, "Iron Ore", EItemType::Material, 99, 0);

    inventory.AddItemData(potion);
    inventory.AddItemData(sword);
    inventory.AddItemData(ironOre);

    inventory.AddItem(potion.Id, 5);
    inventory.AddItem(ironOre.Id, 120);
    inventory.AddItem(sword.Id, 3);

    inventory.RemoveItem(ironOre.Id, 115);
    inventory.RemoveItem(potion.Id, 4);

    inventory.PrintInventory();

    const PlayerSaveData playerSaveData = MakePlayerSaveData(inventory, playerName);
    if (ESaveResult::Success != saveSystem.SavePlayerToFileTagged(playerSaveData))
    {
        std::cout << saveSystem.GetLastError() << '\n';
        return;
    }
    else
    {
        std::cout << "Save succeeded to save file.\n";
    }
}

void TestLoadPlayerData(SaveSystem &saveSystem)
{
    std::cout << "##### TestLoadInvenSlots #####\n";
    PlayerSaveData playerSaveData;
    if (ESaveResult::Success != saveSystem.LoadPlayerFromFileTagged(playerSaveData))
    {
        std::cout << saveSystem.GetLastError() << '\n';
        return;
    }
    else
    {
        std::cout << "Load Succeeded to load file.\n";
    }

    if (SAVE_DATA_VERSION != playerSaveData.Version)
    {
        std::cout << "Load failed to load file. Different Version.\n";
        return;
    }

    InventoryComponent inventory;
    ItemData potion(1001, "Health Potion", EItemType::Consumable, 10, 0);
    ItemData sword(2001, "Sword", EItemType::Weapon, 1, 0);
    ItemData ironOre(3001, "Iron Ore", EItemType::Material, 99, 0);

    inventory.AddItemData(potion);
    inventory.AddItemData(sword);
    inventory.AddItemData(ironOre);

    if (EInventoryResult::Success != inventory.LoadFromSaveData(playerSaveData.Inventory))
    {
        std::cout << saveSystem.GetLastError() << '\n';
        return;
    }
    const std::string playerName = playerSaveData.PlayerName;
    std::cout << "Player Name: " << playerName << '\n';
    inventory.PrintInventory();
}

int main()
{
    SaveSystem saveSystem;
    TestSaveInvenSlots(saveSystem);
    std::cout << '\n';
    TestLoadInvenSlots(saveSystem);
    std::cout << '\n';
    TestSavePlayerData(saveSystem);
    std::cout << '\n';
    TestLoadPlayerData(saveSystem);
    return 0;
}