#include <iostream>

#include "PointerReference.h"

int main()
{
    int a = 200;
    int *ptr_a = &a;
    std::cout << "a original: " << a << '\n';
    *ptr_a = 100;
    std::cout << "a : " << a << '\n';

    std::cout << "----------------\n";
    int b = 300;
    int &ref_b = b;
    std::cout << "b original: " << b << '\n';
    ref_b = 400;
    std::cout << "b : " << b << '\n';

    std::cout << "----------------\n";
    std::cout << "IncreaseValueByPointer(&a, 50)\n";
    IncreaseValueByPointer(&a, 50);
    std::cout << "a : " << a << '\n';

    std::cout << "----------------\n";
    std::cout << "IncreaseValueByPointer(ptr_a, 50)\n";
    IncreaseValueByPointer(ptr_a, 50);
    std::cout << "a : " << a << '\n';

    std::cout << "----------------\n";
    std::cout << "IncreaseValueByReference(ref_b, 50)\n";
    IncreaseValueByReference(ref_b, 50);
    std::cout << "b : " << b << '\n';

    std::cout << "----------------\n";
    ptr_a = nullptr;
    std::cout << "ptr_a = nullptr => IncreaseValueByPointer(ptr_a, 50)\n";
    IncreaseValueByPointer(ptr_a, 50);
    std::cout << "a : " << a << '\n';

    std::cout << "----------------\n";
    int c = 500;
    ptr_a = &a;
    int *ptr_c = &c;
    std::cout << "a original: " << a << '\n';
    std::cout << "c original: " << c << '\n';
    std::cout << "SwapByPointer(ptr_a, ptr_c)\n";
    SwapByPointer(ptr_a, ptr_c);
    std::cout << "a : " << a << '\n';
    std::cout << "c : " << c << '\n';

    std::cout << "----------------\n";
    int d = 600;
    int &ref_d = d;
    std::cout << "b original: " << b << '\n';
    std::cout << "d original: " << d << '\n';
    std::cout << "SwapByReference(ref_b, ref_d)\n";
    SwapByReference(ref_b, ref_d);
    std::cout << "b : " << b << '\n';
    std::cout << "d : " << d << '\n';

    return 0;
}