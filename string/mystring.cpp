#include "mystring.h"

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
        capacity_ = (size_ + 1) * 2;
        char* temp = new char[capacity_ + 1];
        std::memcpy(temp, data_, size_ + 1);

        delete[] data_;
        data_ = temp;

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
    char* temp = new char[capacity_ + 1];

    std::memcpy(temp, data_, size_ + 1);
    delete[] data_;
    data_ = temp;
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

    String result(count, '\0');

    std::memcpy(result.data_, data_ + start, count);

    return result;
}
