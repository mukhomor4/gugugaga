#include <iostream>
#include <cstdint>
#include "Fraction.h"
int main()
{
    try {
        int32_t num = 2, den = 6;
        Fraction a(num, den), b(a), c = b;
        a = { 1, 2 };
        b = { 3, 8 };
        std::cout << a * b;
    }
    catch (const char* msg)
    {
        std::cout << msg << '\n';
    }
    std::cout << "11 11 2026!\n";
}