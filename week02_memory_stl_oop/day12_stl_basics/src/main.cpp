#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <stack>
#include <unordered_map>

#include "InventoryPractice.h"

void TestVector(const int32_t itemCount)
{
    std::vector<ItemData> itemVector;
    itemVector.reserve(itemCount);
    for (int32_t ii = 0; ii < itemCount; ++ii)
    {
        ItemData itemData((ii + 1), std::string("Simple Item #") + std::to_string(ii + 1), ((ii % 3) + 1));
        itemVector.push_back(itemData);
    }

    PrintItemDataInVector(itemVector);
}

void TestUnorderedMap(const int32_t itemCount)
{
    std::unordered_map<ItemId, ItemData> itemUnorderedMap;
    for (int32_t ii = 0; ii < itemCount; ++ii)
    {
        ItemData itemData((ii + 1), std::string("Simple Item #") + std::to_string(ii + 1), ((ii % 3) + 1));
        itemUnorderedMap.emplace(itemData.ID, itemData);
    }

    PrintItemDataInUnorderedMap(itemUnorderedMap);

    const ItemData *FoundItemData = FindItemData(4, itemUnorderedMap);
    if (nullptr != FoundItemData)
    {
        std::cout << "Found Item: " << FoundItemData->Name << '\n';
    }
}

void TestQueue()
{
    std::queue<ItemName> itemUsingQueue;
    itemUsingQueue.push("Using Item #1");
    itemUsingQueue.push("Using Item #2");
    itemUsingQueue.push("Using Item #3");
    itemUsingQueue.push("Using Item #4");
    itemUsingQueue.push("Using Item #5");

    const size_t count = itemUsingQueue.size();
    for (size_t ii = 0; ii < count; ++ii)
    {
        std::cout << "Using Item: " << itemUsingQueue.front() << '\n';
        itemUsingQueue.pop();
    }
}

void TestStack()
{
    std::stack<ItemName> itemUsedLogStack;
    itemUsedLogStack.emplace("Used Item #1");
    itemUsedLogStack.emplace("Used Item #2");
    itemUsedLogStack.emplace("Used Item #3");
    itemUsedLogStack.emplace("Used Item #4");
    itemUsedLogStack.emplace("Used Item #5");

    const size_t count = itemUsedLogStack.size();
    for (size_t ii = 0; ii < count; ++ii)
    {
        std::cout << "Used Item: " << itemUsedLogStack.top() << '\n';
        itemUsedLogStack.pop();
    }
}

int main()
{
    const int32_t itemCount = 10;
    TestVector(itemCount);
    TestUnorderedMap(itemCount);
    TestQueue();
    TestStack();

    return 0;
}
