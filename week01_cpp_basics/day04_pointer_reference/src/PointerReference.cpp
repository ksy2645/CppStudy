#include <iostream>

#include "PointerReference.h"

void IncreaseValueByPointer(int *ptr_value, const int amount)
{
    if (nullptr == ptr_value)
    {
        std::cout << "ptr_value is nullptr\n";
        return;
    }
    *ptr_value += amount;
}

void IncreaseValueByReference(int &ref_value, const int amount)
{
    ref_value += amount;
}

void SwapByPointer(int *ptr_a, int *ptr_b)
{
    if (nullptr == ptr_a || nullptr == ptr_b)
    {
        std::cout << "ptr_a or ptr_b is nullptr\n";
        return;
    }

    int temp = *ptr_a;
    *ptr_a = *ptr_b;
    *ptr_b = temp;
}

void SwapByReference(int &ref_a, int &ref_b)
{
    int temp = ref_a;
    ref_a = ref_b;
    ref_b = temp;
}
