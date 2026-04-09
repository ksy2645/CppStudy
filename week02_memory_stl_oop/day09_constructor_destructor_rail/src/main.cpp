#include <iostream>

#include "ResourceOwner.h"

void TestPointer()
{
    std::cout << "----- ResourceOwner ptr (heap)-----\n";
    ResourceOwner *resourceOwnerPtr = new ResourceOwner("ResourceOwner ptr");
    resourceOwnerPtr->Use();
    resourceOwnerPtr->PrintStatus();
    delete resourceOwnerPtr;
    resourceOwnerPtr = nullptr;
    // resourceOwnerPtr, this variable must be manual destroy.
    // resourceOwnerPtr->PrintStatus(); // <- this is danger.
    // if want use this without nullptr exist, you should rapping a function
}

void TestEarlyReturn()
{
    std::cout << "----- ResourceOwner EarlyReturn -----\n";
    ResourceOwner ResourceOwner("EarlyReturnResource");
    return;
}

void TestArray()
{
    std::cout << "----- ResourceOwner Array -----\n";
    const int objCount = 6;
    ResourceOwner ResourceOwners[objCount] =
        {
            {"ResourceOwner_0"},
            {"ResourceOwner_1"},
            {"ResourceOwner_2"},
            {"ResourceOwner_3"},
            {"ResourceOwner_4"},
            {"ResourceOwner_5"},
        };
}

int main()
{
    TestPointer();

    std::cout << "----- ResourceOwner in main() scope -----\n";
    ResourceOwner mainResource("MainResource");
    mainResource.Use();
    mainResource.PrintStatus();
    // mainResource will destroy at end of main()

    std::cout << "----- ResourceOwner in a scope -----\n";
    {
        ResourceOwner scopeResource("ScopeResource");
        scopeResource.Use();
        scopeResource.PrintStatus();
        // scopeResource will destroy at end of this scope
    }

    TestEarlyReturn();

    TestArray();

    std::cout << "--------------------\n";
    return 0;
}
