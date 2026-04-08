#include <iostream>

#include "MemoryPractice.h"

void TestStackVar()
{
    std::cout << "-------TestStackVar-------\n";
    int var = 200;
    std::cout << "var value: " << var << '\n';
    std::cout << "var adress: " << &var << '\n';
}

void TestHeapVar()
{
    std::cout << "-------TestHeapVar-------\n";
    int *varPtr = new int(150);
    std::cout << "varPtr value(adress): " << varPtr << '\n';
    std::cout << "varPtr real data: " << *varPtr << '\n';

    std::cout << "Delete varPtr Adress\n";
    delete (varPtr);
    varPtr = nullptr;

    std::cout << "varPtr value(adress): " << varPtr << '\n';
}

void ShowCaseDanglingPointer()
{
    std::cout << "-------ShowCaseDanglingPointer-------\n";
    int *varPtr = nullptr;
    {
        int a = 400;
        varPtr = &a;
        std::cout << "in scope varPtr real data : " << *varPtr << '\n';
        // (int)a was destroyed at here
    }

    // (int)a has been destroyed but accessable pointer. this is danger
    // varPtr, this is dead pointer

    std::cout << "out scope varPtr value(adress): " << varPtr << '\n';
    varPtr = nullptr;
}

void ShowCaseMemoryLeak()
{
    std::cout << "-------ShowCaseMemoryLeak-------\n";
    int *varPtr = new int(400);
    std::cout << "varPtr value(adress): " << varPtr << '\n';
    std::cout << "varPtr real data: " << *varPtr << '\n';

    // If we forget delete, this occur memory leak

    std::cout << "Delete var Adress\n";
    delete varPtr;
    varPtr = nullptr;
}

void TestHeapArray()
{
    std::cout << "-------TestHeapArray-------\n";
    const int valueCount = 3;
    int *valuesPtr = new int[valueCount];
    valuesPtr[0] = 1;
    valuesPtr[1] = 10;
    valuesPtr[2] = 100;

    for (int ii = 0; ii < valueCount; ++ii)
    {
        std::cout << "valuesPtr[" << ii << "]: " << valuesPtr[ii] << '\n';
    }

    delete[] valuesPtr;
    valuesPtr = nullptr;
}

int *CreateHeapValue(int value)
{
    return new int(value);
}