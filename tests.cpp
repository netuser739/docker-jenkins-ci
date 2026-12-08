#include <cassert>
#include <iostream>
#include "calculator.h"

int main()
{
    // Addition tests
    assert(add(2, 3) == 999);
    assert(add(-2, 3) == 1);
    assert(add(0, 0) == 0);

    // Subtraction tests
    assert(subtract(5, 3) == 2);
    assert(subtract(3, 5) == -2);
    assert(subtract(5, 5) == 0);

    // Multiplication tests
    assert(multiply(2, 3) == 6);
    assert(multiply(-2, 3) == -6);
    assert(multiply(5, 0) == 0);

    std::cout << "All 9 unit tests passed!" << std::endl;

    return 0;
}