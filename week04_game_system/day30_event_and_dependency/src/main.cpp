#include <iostream>
#include "Character.h"
#include "BattleLog.h"

void TestHealthAndInventory()
{
    std::cout << "##### TestHealthAndInventory #####\n";
    BattleLog inventoryLog("Inventory");
    BattleLog battleLog("Battle");
    Character player("Knight", 40, 40);
    player.BindInventoryEvents(inventoryLog);
    player.BindHealthEvents(battleLog);

    ItemData potion(1001, "Health Potion", EItemType::Consumable, 10, 0);
    ItemData sword(2001, "Sword", EItemType::Weapon, 1, 0);
    ItemData ironOre(3001, "Iron Ore", EItemType::Material, 99, 0);

    player.GetInventory().AddItemData(potion);
    player.GetInventory().AddItemData(ironOre);

    player.GetInventory().AddItem(1001, 5);
    player.GetInventory().AddItem(3001, 120);

    player.GetInventory().PrintInventory();

    player.GetInventory().RemoveItem(ironOre.Id, 120);
    player.GetInventory().RemoveItem(potion.Id, 4);

    std::cout << "===============\n";
    player.TakeDamage(30);
    player.PrintStatus();

    player.Heal(10);
    player.PrintStatus();

    player.TakeDamage(30);
    player.PrintStatus();

    std::cout << "===============\n";
    inventoryLog.PrintAll();
    std::cout << "\n";
    battleLog.PrintAll();
}

void TestBasics()
{
    std::cout << "##### TestBasics #####\n";
    BattleLog battleLog("Battle");
    Character player("Knight", 40, 40);
    player.GetHealth().SetOnHealthChanged(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP)
        {
            battleLog.AddLog("[" + player.GetName() + "]'s HP: " + std::to_string(oldHP) + "->" + std::to_string(currentHP) + "/" + std::to_string(maxHP));
        });

    player.GetHealth().SetOnHealthChanged(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP)
        {
            battleLog.AddLog("[" + player.GetName() + "]'s HP: " + std::to_string(oldHP) + "->" + std::to_string(currentHP) + "/" + std::to_string(maxHP));
        });

    player.GetHealth().SetOnDamaged(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)
        {
            battleLog.AddLog("[" + player.GetName() + "] take Damage " + std::to_string(amount));
        });

    player.GetHealth().SetOnHealed(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)
        {
            battleLog.AddLog("[" + player.GetName() + "] take Heal " + std::to_string(amount));
        });

    player.GetHealth().SetOnDeath(
        [&battleLog, &player]()
        {
            battleLog.AddLog("[" + player.GetName() + "] is Dead.");
        });

    std::cout << "===============\n";
    player.TakeDamage(30);
    player.PrintStatus();

    player.Heal(10);
    player.PrintStatus();

    player.TakeDamage(30);
    player.PrintStatus();

    std::cout << "===============\n";
    battleLog.PrintAll();
}

void TestMultiDelegate()
{
    std::cout << "##### TestMultiDelegate #####\n";
    BattleLog battleLog("Battle");
    Character player("Knight", 40, 40);

    size_t onHealthChangedHandle1 = player.GetHealth().AddOnHealthChanged(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP)
        {
            battleLog.AddLog("[" + player.GetName() + "]'s HP: " + std::to_string(oldHP) + "->" + std::to_string(currentHP) + "/" + std::to_string(maxHP));
        });

    size_t onHealthChangedHandle2 = player.GetHealth().AddOnHealthChanged(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP)
        {
            battleLog.AddLog("[" + player.GetName() + "]'s HP: " + std::to_string(oldHP) + "->" + std::to_string(currentHP) + "/" + std::to_string(maxHP) + " #2");
        });

    player.GetHealth().SetOnDamaged(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)
        {
            battleLog.AddLog("[" + player.GetName() + "] take Damage " + std::to_string(amount));
        });

    player.GetHealth().SetOnDamaged(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)
        {
            battleLog.AddLog("[" + player.GetName() + "] take Damage " + std::to_string(amount));
        });

    player.GetHealth().SetOnHealed(
        [&battleLog, &player](int32_t oldHP, int32_t currentHP, int32_t maxHP, int32_t amount)
        {
            battleLog.AddLog("[" + player.GetName() + "] take Heal " + std::to_string(amount));
        });

    player.GetHealth().SetOnDeath(
        [&battleLog, &player]()
        {
            battleLog.AddLog("[" + player.GetName() + "] is Dead.");
        });

    std::cout << "===============\n";
    player.TakeDamage(30);
    player.PrintStatus();

    player.Heal(30);
    player.PrintStatus();

    player.GetHealth().RemoveOnHealthChanged(onHealthChangedHandle2);

    std::cout << "===============\n";
    player.TakeDamage(30);
    player.PrintStatus();

    player.Heal(10);
    player.PrintStatus();

    player.TakeDamage(30);
    player.PrintStatus();
    std::cout << "===============\n";
    battleLog.PrintAll();
}

int main()
{
    TestBasics();
    std::cout << "\n";
    TestMultiDelegate();
    std::cout << "\n";
    TestHealthAndInventory();

    return 0;
}