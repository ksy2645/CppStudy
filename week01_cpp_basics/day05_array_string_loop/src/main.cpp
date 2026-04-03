#include <iostream>
#include <string>

#include "ItemUtility.h"

void TestPrintStringArray()
{
    const int itemCount = 5;
    std::string itemNames[itemCount] = {"Sword", "Bow", "Potion", "Shield", "Helmet"};

    std::cout << "----- Using range-based for loop -----\n";
    for (const std::string &itemName : itemNames)
    {
        std::cout << "Item: " << itemName << '\n';
    }

    std::cout << "\n----- Using traditional for loop -----\n";
    PrintItemNames(itemNames, itemCount);

    std::cout << "\n----- Using while loop -----\n";
    PrintItemNamesWithWhile(itemNames, itemCount);

    std::cout << "\n----- Checking for item -----\n";
    if (HasItemName(itemNames, itemCount, "Potion"))
    {
        std::cout << "Potion is in the item list.\n";
    }
    else
    {
        std::cout << "Potion is not in the item list.\n";
    }

    std::cout << "\n----- Finding longest item name -----\n";
    std::string longestItemName = FindLongestItemName(itemNames, itemCount);
    std::cout << "Longest item name: " << longestItemName << '\n';

    std::cout << "\n----- Counting specific item -----\n";
    const int potionCount = CountItem(itemNames, itemCount, "Potion");
    std::cout << "Number of Potions: " << potionCount << '\n';

    std::cout << "\n----- Finding shortest item name -----\n";
    std::string shortestItemName = FindShortestItemName(itemNames, itemCount);
    std::cout << "Shortest item name: " << shortestItemName << '\n';
}

void TestPrintIntArray()
{
    const int monsterCount = 5;
    int monsterHP[monsterCount] = {100, 150, 80, 120, 90};

    std::cout << "----- PrintMonstersHP -----\n";
    PrintMonstersHP(monsterHP, monsterCount);

    std::cout << "\n----- Find max HP -----\n";
    int maxHP = FindMaxValue(monsterHP, monsterCount);
    std::cout << "Max HP: " << maxHP << '\n';
}

int main()
{
    TestPrintStringArray();
    std::cout << "\n=============================\n\n";
    TestPrintIntArray();
    return 0;
}