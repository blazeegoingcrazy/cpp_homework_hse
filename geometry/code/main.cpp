#include <iostream>

#include "line.h"

int main() {
	Point p = { 0, 0 };
	Line l = { 1, 0, -1 };
	std::cout << Distance(p, l);
}