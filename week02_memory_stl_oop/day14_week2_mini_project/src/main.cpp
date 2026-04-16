#include <iostream>
#include <memory>

#include "Player.h"
#include "Monster.h"
#include "BattleLog.h"
#include "ItemData.h"

void DoBattle(Player &player, Monster &monster, BattleLog &logger, bool &isEndBattleOut)
{
    std::cout << "======= Do Battle ======\n";
    player.Attack(monster);
    logger.AddEventLog(player.GetName() + " attack " + monster.GetName() + ".");
    logger.AddHistory(player.GetName() + " attack " + monster.GetName() + ".");
    if (monster.IsDead())
    {
        logger.AddEventLog(monster.GetName() + "is Dead. " + player.GetName() + " is Winner.");
        logger.AddHistory(monster.GetName() + " is Dead. " + player.GetName() + " is Winner.");
        isEndBattleOut = true;
        return;
    }

    monster.Attack(player);
    logger.AddEventLog(monster.GetName() + " attack " + player.GetName() + ".");
    logger.AddHistory(monster.GetName() + " attack " + player.GetName() + ".");
    if (player.IsDead())
    {
        logger.AddEventLog(player.GetName() + " is Dead. " + monster.GetName() + " is Winner.");
        logger.AddHistory(player.GetName() + " is Dead. " + monster.GetName() + " is Winner.");

        isEndBattleOut = true;
        return;
    }

    if (player.AutoUsePotion())
    {
        logger.AddEventLog(player.GetName() + " used potion.");
        logger.AddHistory(player.GetName() + " used potion.");
    }

    std::cout << "\n";
    player.PrintStatus();
    monster.PrintStatus();
}

void SimulateBattle(Player &player, Monster &monster, BattleLog &logger)
{
    bool isEndBattle = false;
    while (!isEndBattle)
    {
        DoBattle(player, monster, logger, isEndBattle);
    }

    std::cout << "=== SimulateBattle END ===\n";
    player.PrintStatus();
    monster.PrintStatus();
}

int main()
{
    BattleLog logger;

    Player player("Kim", 200, 200, 20);
    player.AddItem(ItemData(1001, "Potion", 50, 6));
    std::unique_ptr<Monster> monster = std::make_unique<Monster>("Goblin", 250, 300, 32);

    SimulateBattle(player, *monster, logger);

    logger.PrintAndClearEventLogs();
    // logger.PrintRecentHistory();
    return 0;
}