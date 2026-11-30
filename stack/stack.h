#pragma once

// Один блок стэка
struct Node {
	char* value_ = nullptr;
	Node* next = nullptr;
};

struct stack
{
	size_t size_ = 0;
	Node* head_ = nullptr;
};

// Методы
void Push(stack& stack, const char* str);
void Pop(stack& stack);
void Clear(stack& stack);
size_t Size(stack stack);
const char* Top(const stack& stack);