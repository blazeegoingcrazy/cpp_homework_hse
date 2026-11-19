#include <iostream>

#include "stack.h"
#include <string>

int main() {
    stack s1;

    s1.Push("A");
    s1.Push("B");
    s1.Push("C");
    std::cout << s1.Top().value();
}