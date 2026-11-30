#include <iostream>

#include "stack.h"

int main() {
    stack testik;
    
    char check[50] = "Первая строка";
    Push(testik, check);
    std::cout << Top(testik);
    Pop(testik);
    std::cout << Size(testik);

    Clear(testik);
}