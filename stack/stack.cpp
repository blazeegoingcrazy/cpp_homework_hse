#include "stack.h"
#include <utility>

stack::stack(const stack& other)
{
	if (other.head_ == nullptr) {
		return;
	}

	Node* current = other.head_;

	Node* temp_Node = new Node{};
	temp_Node->value_ = current->value_;
	
	head_ = temp_Node;

	Node* tail = head_;
	current = current->next;

	while (current != nullptr) {
		Node* newNode = new Node{};
		newNode->value_ = current->value_;

		tail->next = newNode;
		tail = newNode;
		current = current->next;
	}

	size_ = other.size_;
}

stack::~stack()
{
	Clear();
}

stack& stack::operator=(const stack& other)
{
	stack temp(other);

	std::swap(head_, temp.head_);
	std::swap(size_, temp.size_);
	return *this;
}

void stack::Push(const std::string& str)
{
	Node* newNode = new Node{};

	newNode->next = head_;
	newNode->value_ = str;
	head_ = newNode;

	++size_;
}

void stack::Pop()
{
	if (size_ == 0) {
		return;
	}

	Node* temp_ptr = head_->next;
	delete head_;
	head_ = temp_ptr;

	--size_;
}

std::optional<std::string> stack::Top() const
{
	if (size_ == 0) {
		return std::nullopt;
	}
	return head_->value_;
}

void stack::Clear()
{
	while (size_ != 0) {
		Pop();
	}
}

int stack::Size() const
{
	return size_;
}