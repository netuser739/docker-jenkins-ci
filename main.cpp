#include <iostream>
#include "calculator.h"

int main()
{
    std::cout << "Hello from Docker and Jenkins! CI/CD updated!"
              << std::endl;

    std::cout << "Addition: " << add(5, 3) << std::endl;
    std::cout << "Subtraction: " << subtract(5, 3) << std::endl;
    std::cout << "Multiplication: " << multiply(5, 3) << std::endl;

    std::cout << "Application updated!" << std::endl;
    
    return 0;
}