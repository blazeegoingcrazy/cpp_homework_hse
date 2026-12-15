#include "string.hpp"

size_t String::Size() const
{
    return size_;
}

size_t String::Length() const
{
    return size_;
}

size_t String::Capacity() const
{
    return capacity_;
}

bool String::Empty() const
{
    return size_ == 0;
}

void String::Clear()
{
    size_ = 0;
    data_[0] = '\0';
}

char* String::Data()
{
    return data_;
}

const char* String::Data() const
{
    return data_;
}

void String::PushBack(char c)
{
    if (size_ >= capacity_) {
        // Перевыделение памяти
        size_t new_capacity = (size_ + 1) * 2;

        char* temp = new char[new_capacity + 1];

        std::memcpy(temp, data_, size_ + 1);

        delete[] data_;

        data_ = temp;
        capacity_ = new_capacity;
    }

    // size_ < capacity_
    data_[size_] = c;
    size_++;
    data_[size_] = '\0';
}

void String::PopBack()
{
    if (this->Empty()) {
        return;
    }
    data_[size_ - 1] = '\0';
    size_--;

}

void String::ShrinkToFit()
{
    if (capacity_ <= size_) {
        return;
    }

    // Есть избыточная память
    capacity_ = size_;
    char* temp = new char[size_ + 1];

    std::memcpy(temp, data_, size_ + 1);

    delete[] data_;

    data_ = temp;
    capacity_ = size_;
}

char& String::Front()
{
    return this->Data()[0];
}

const char& String::Front() const
{
    return this->Data()[0];
}

char& String::Back()
{
    return this->Data()[size_ - 1];
}

const char& String::Back() const
{
    return this->Data()[size_ - 1];
}

size_t String::Find(const String& substring) const
{
    if (substring.size_ > size_) {
        return size_;
    }

    for (size_t i = 0; i <= size_ - substring.size_; ++i) {
        if (std::memcmp(data_ + i, substring.data_,
            substring.size_) == 0) {
            return i;
        }
    }

    return size_;
}

size_t String::Rfind(const String& substring) const
{
    if (substring.size_ > size_) {
        return size_;
    }

    size_t i = size_ - substring.size_;

    while (true) {
        if (std::memcmp(data_ + i, substring.data_,
            substring.size_) == 0) {
            return i;
        }

        if (i == 0) {
            break;
        }

        --i;
    }

    return size_;
}

String String::Substr(size_t start, size_t count) const
{
    if (start >= size_) {
        return String();
    }

    count = std::min(count, size_ - start);

    return String(*this, start, count);
}

String::String(const String& s, size_t start, size_t cnt)
    : size_(cnt), capacity_(cnt), data_(new char[cnt + 1])
{
    std::memcpy(data_, s.data_ + start, cnt);

    data_[size_] = '\0';
}
