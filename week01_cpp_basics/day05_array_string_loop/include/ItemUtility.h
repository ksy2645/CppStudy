#pragma once
#include <string>

bool HasItemName(const std::string *itemNames, int size, const std::string &itemName);
std::string FindLongestItemName(const std::string itemNames[], int size);
void PrintItemNames(const std::string *itemNames, int size);
void PrintItemNamesWithWhile(const std::string *itemNames, int size);
int CountItem(const std::string *itemNames, int size, const std::string &targetItemName);
std::string FindShortestItemName(const std::string itemNames[], int size);

void PrintMonstersHP(const int *array, int size);
int FindMaxValue(const int *array, int size);