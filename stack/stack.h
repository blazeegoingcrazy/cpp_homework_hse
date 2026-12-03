#pragma once

#include <cstddef>

// Один блок стэка
struct Node {
	char* value_ = nullptr;
	Node* next = nullptr;
};

struct Stack
{
	std::size_t size_ = 0;
	Node* head_ = nullptr;
};

// Методы
void Push(Stack* stack, const char* str);
void Pop(Stack* stack);
void Clear(Stack* stack);
std::size_t Size(const Stack* stack);
const char* Top(const Stack* stack);