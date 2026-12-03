
#include "stack.h"
#include <cstring>

void Push(Stack* stack, const char* str)
{
    if (str == nullptr) {
        return;
    }

    std::size_t len = std::strlen(str);
    char* copy = new char[len + 1];
    std::strcpy(copy, str);

    Node* newNode = new Node{ copy, stack->head_ };

    stack->head_ = newNode;
    ++stack->size_;
}

void Pop(Stack* stack)
{
    if (stack->head_ == nullptr) {
        return;
    }

    Node* temp = stack->head_;
    stack->head_ = stack->head_->next;

    delete[] temp->value_;
    delete temp;
    --stack->size_;
}

const char* Top(const Stack* stack)
{
    if (stack->head_ == nullptr) {
        return nullptr;
    }

    return stack->head_->value_;
}

void Clear(Stack* stack)
{
    while (stack->head_ != nullptr) {
        Pop(stack);
    }
}

std::size_t Size(const Stack* stack)
{
    return stack->size_;
}
