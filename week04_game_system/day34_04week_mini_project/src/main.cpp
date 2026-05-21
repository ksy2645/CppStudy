#include <iostream>

#include "SaveSystem.h"
#include "Character.h"

void AddItemDataBase(InventoryComponent &outInven)
{
    outInven.AddItemData(ItemData(1001,
                                  20,
                                  "Health Potion",
                                  EItemType::Consumable,
                                  0,
                                  30));
    outInven.AddItemData(ItemData(1002,
                                  20,
                                  "Health Potion 2",
                                  EItemType::Consumable,
                                  0,
                                  40));
    outInven.AddItemData(ItemData(2001,
                                  1,
                                  "Iron Sword",
                                  EItemType::Weapon,
                                  20,
                                  0));
    outInven.AddItemData(ItemData(3001,
                                  99,
                                  "Iron Ore",
                                  EItemType::Material,
                                  0,
                                  0));
}

void NoticeFailAddItem(InventoryComponent &outInven, int32_t id, int32_t count)
{
    const InventoryResult rv = outInven.AddItem(id, count);
    if (false == rv.IsSuccess())
    {
        std::cout << rv.Message << '\n';
    }
}

void NoticeFailRemoveItem(InventoryComponent &outInven, int32_t id, int32_t count)
{
    const InventoryResult rv = outInven.RemoveItem(id, count);
    if (false == rv.IsSuccess())
    {
        std::cout << rv.Message << '\n';
    }
}

void NoticeFailUseItem(Character &outCharacter, int32_t id)
{
    const UseItemResult rv = outCharacter.UseItem(id);
    if (false == rv.IsSuccess())
    {
        std::cout << rv.Message << '\n';
    }
}

void TestSavePlayerData(SaveSystem &saveSys)
{
    Character player("KIM LEE", 40, 100, 10, 12, 3);
    InventoryComponent &inven = player.GetInventory();
    AddItemDataBase(inven);

    NoticeFailAddItem(inven, 1001, 5);
    NoticeFailAddItem(inven, 3001, 120);
    NoticeFailAddItem(inven, 2001, 3);

    NoticeFailRemoveItem(inven, 3001, 115);
    NoticeFailRemoveItem(inven, 1001, 4);

    saveSys.SavePlayerDataToFile(player.MakePlayerData());
}

void TestLoadPlayerData(SaveSystem &saveSys)
{
    Logger battleLogs("Battle Log");
    Logger invenLogs("Inven Log");
    Character player("NoName", 0, 0, 0, 0, 0);
    InventoryComponent &inven = player.GetInventory();
    AddItemDataBase(inven);

    player.BindBattleEvents(battleLogs);
    player.BindInvenEvents(invenLogs);

    PlayerSaveData playerData;
    const SaveResult rv = saveSys.LoadPlayerDataFromFile(playerData);
    if (false == rv.IsSuccess())
    {
        std::cout << rv.Message << '\n';
        return;
    }

    player.LoadFromSaveData(playerData);

    player.PrintStatus();
    inven.PrintAll();

    NoticeFailUseItem(player, 1001);

    battleLogs.PrintAll();
    invenLogs.PrintAll();
}

void TestCallback()
{
    Logger battleLogs("Battle Log");
    Logger invenLogs("Inven Log");
    Character player("KIM LEE", 20, 50, 10, 12, 3);
    player.BindBattleEvents(battleLogs);
    player.BindInvenEvents(invenLogs);

    InventoryComponent &inven = player.GetInventory();
    AddItemDataBase(inven);

    NoticeFailAddItem(inven, 1001, 5);
    NoticeFailAddItem(inven, 3001, 120);
    NoticeFailAddItem(inven, 2001, 3);

    NoticeFailRemoveItem(inven, 3001, 115);
    NoticeFailRemoveItem(inven, 1001, 4);

    player.TakeDamage(10);
    player.Heal(30);
    player.Heal(50);
    player.TakeDamage(70);

    battleLogs.PrintAll();
    invenLogs.PrintAll();
}

void TestSuccessCase()
{
    Logger battleLogs("Battle Log");
    Logger invenLogs("Inven Log");
    Character player("KIM LEE", 50, 100, 10, 12, 3);
    player.BindBattleEvents(battleLogs);
    player.BindInvenEvents(invenLogs);

    InventoryComponent &inven = player.GetInventory();
    AddItemDataBase(inven);

    NoticeFailAddItem(inven, 1001, 3);
    NoticeFailUseItem(player, 1001);
    NoticeFailAddItem(inven, 1001, 2);

    battleLogs.PrintAll();
    invenLogs.PrintAll();
}

void TestFailCase()
{
    Logger battleLogs("Battle Log");
    Logger invenLogs("Inven Log");
    Character player("KIM LEE", 50, 100, 10, 12, 3);
    player.BindBattleEvents(battleLogs);
    player.BindInvenEvents(invenLogs);

    InventoryComponent &inven = player.GetInventory();
    AddItemDataBase(inven);

    NoticeFailAddItem(inven, 1001, 3);
    NoticeFailUseItem(player, 1003);
    NoticeFailUseItem(player, 1002);
    NoticeFailUseItem(player, 2001);
    NoticeFailUseItem(player, 1001);
    NoticeFailUseItem(player, 1001);
    NoticeFailUseItem(player, 1001);

    battleLogs.PrintAll();
    invenLogs.PrintAll();
}

int main()
{
    SaveSystem saveSys;

    // TestSavePlayerData(saveSys);
    // TestLoadPlayerData(saveSys);
    // TestCallback();
    // TestSuccessCase();
    TestFailCase();
    return 0;
}