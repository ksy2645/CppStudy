#include <iostream>

#include "MemoryPractice.h"

int main()
{
    TestStackVar();
    TestHeapVar();
    ShowCaseDanglingPointer();
    ShowCaseMemoryLeak();
    TestHeapArray();

    std::cout << "-----CreateHeapValue Test-----\n";
    int *heapPtr = CreateHeapValue(25);
    std::cout << "heapValue: " << *heapPtr << '\n';
    delete heapPtr;
    heapPtr = nullptr;
    return 0;
}