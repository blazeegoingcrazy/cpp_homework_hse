#pragma once

#include <string>
#include <optional>

// Один блок стэка
struct Node {
	std::string value_ = "6";
	Node* next = nullptr;
};

class stack
{
public:
	// Конструктор и деструктор
	stack() = default;
	stack(const stack& other);

	~stack();

	// Операторы стэка
	stack& operator=(const stack& other);

	// Методы
	void Push(const std::string& str);
	void Pop();
	void Clear();

	std::optional<std::string> Top() const; // для отличия "" и std::nulopt
	int Size() const;

private:
	int size_ = 0;
	Node* head_ = nullptr;
};

