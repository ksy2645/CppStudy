#include <iostream>

#include "ItemUtility.h"

bool HasItemName(const std::string *itemNames, int size, const std::string &itemName)
{
    if (nullptr == itemNames || size <= 0)
    {
        return false;
    }

    for (int ii = 0; ii < size; ++ii)
    {
        if (itemNames[ii] == itemName)
        {
            return true;
        }
    }
    return false;
}

std::string FindLongestItemName(const std::string itemNames[], int size)
{
    if (size <= 0)
    {
        return std::string();
    }

    std::string longestName = "";
    for (int ii = 0; ii < size; ++ii)
    {
        if (itemNames[ii].length() > longestName.length())
        {
            longestName = itemNames[ii];
        }
    }
    return longestName;
}

void PrintItemNames(const std::string *itemNames, int size)
{
    if (nullptr == itemNames || size <= 0)
    {
        return;
    }

    for (int ii = 0; ii < size; ++ii)
    {
        std::cout << "Item " << ii + 1 << ": " << itemNames[ii] << '\n';
    }
}

void PrintItemNamesWithWhile(const std::string *itemNames, int size)
{
    if (nullptr == itemNames || size <= 0)
    {
        return;
    }

    int counter = 0;
    while (counter < size)
    {
        std::cout << "item " << counter + 1 << ": " << itemNames[counter] << '\n';
        ++counter;
    }
}

int CountItem(const std::string *itemNames, int size, const std::string &targetItemName)
{
    if (nullptr == itemNames || size <= 0)
    {
        return 0;
    }

    int count = 0;
    for (int ii = 0; ii < size; ++ii)
    {
        if (itemNames[ii] == targetItemName)
        {
            count++;
        }
    }
    return count;
}

std::string FindShortestItemName(const std::string itemNames[], int size)
{
    if (size <= 0)
    {
        return std::string();
    }

    std::string shortestName = itemNames[0];
    for (int ii = 1; ii < size; ++ii)
    {
        if (itemNames[ii].length() < shortestName.length())
        {
            shortestName = itemNames[ii];
        }
    }
    return shortestName;
}

void PrintMonstersHP(const int *array, int size)
{
    if (nullptr == array || size <= 0)
    {
        return;
    }

    for (int ii = 0; ii < size; ++ii)
    {
        std::cout << "Monster HP: " << array[ii] << '\n';
    }
}

int FindMaxValue(const int *array, int size)
{
    if (nullptr == array || size <= 0)
    {
        return 0;
    }

    int maxValue = array[0];
    for (int ii = 1; ii < size; ++ii)
    {
        if (array[ii] > maxValue)
        {
            maxValue = array[ii];
        }
    }
    return maxValue;
}
