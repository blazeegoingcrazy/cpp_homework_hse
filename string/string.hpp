#pragma once
#include <iostream>
#include <algorithm>
#include <cstring>

class String
{
public:
	// Конструкторы и деструктор
	String() {
		data_ = new char[1];
		data_[0] = '\0';
	}

	String(const char* str) {
		size_ = std::strlen(str);
		capacity_ = (size_ + 1) * 2;
		data_ = new char[capacity_ + 1];

		std::strcpy(data_, str);
	}

	String(size_t n, char c) {
		size_ = n;
		capacity_ = (size_ + 1) * 2;

		data_ = new char[capacity_ + 1];

		std::fill(data_, data_ + n, c);
		data_[size_] = '\0';
	}

	String(const String& other) {
		size_ = other.size_;
		capacity_ = other.capacity_;

		data_ = new char[capacity_ + 1];
		std::memcpy(data_, other.data_, size_ + 1);
	}

	~String() {
		delete[] data_;
	}

	// Операторы
	String& operator=(const String& other)
	{
		if (this == &other) {
			return *this;
		}

		if (other.size_ > capacity_) {
			char* temp = new char[other.capacity_ + 1];

			delete[] data_;

			data_ = temp;
			capacity_ = other.capacity_;
		}

		std::memcpy(data_, other.data_, other.size_ + 1);

		size_ = other.size_;

		return *this;
	}

	char& operator[](size_t index)
	{
		return this->Data()[index];
	}

	const char& operator[](size_t index) const
	{
		return this->Data()[index];
	}

	friend bool operator==(const String& lhs,
		const String& rhs)
	{
		if (lhs.size_ != rhs.size_) {
			return false;
		}

		return std::memcmp(lhs.data_, rhs.data_,
			lhs.size_) == 0;
	}

	friend bool operator<(const String& lhs,
		const String& rhs)
	{
		size_t min_size = std::min(lhs.size_, rhs.size_);

		int result = std::memcmp(lhs.data_,
			rhs.data_, min_size);

		if (result != 0) {
			return result < 0;
		}

		return lhs.size_ < rhs.size_;
	}

	friend bool operator>(const String& lhs,
		const String& rhs)
	{
		return rhs < lhs;
	}

	friend bool operator<=(const String& lhs,
		const String& rhs)
	{
		return !(rhs < lhs);
	}

	friend bool operator>=(const String& lhs,
		const String& rhs)
	{
		return !(lhs < rhs);
	}

	String& operator+=(const String& other)
	{
		size_t new_size = size_ + other.size_;

		if (new_size > capacity_) {
			size_t new_capacity = (new_size + 1) * 2;
			char* temp = new char[new_capacity + 1];

			std::memcpy(temp, data_, size_ + 1);

			delete[] data_;
			data_ = temp;
			capacity_ = new_capacity;
		}

		std::memcpy(data_ + size_, other.data_, other.size_);

		size_ = new_size;
		data_[size_] = '\0';

		return *this;
	}

	String& operator+=(char c)
	{
		PushBack(c);
		return *this;
	}
	
	// Методы
	size_t Size() const;
	size_t Length() const;
	size_t Capacity() const;

	bool Empty() const;

	void Clear();

	char* Data();
	const char* Data() const;

	void PushBack(char c);
	void PopBack();

	void ShrinkToFit();

	char& Front();
	const char& Front() const;
	char& Back();
	const char& Back() const;

	size_t Find(const String& substring) const;
	size_t Rfind(const String& substring) const;

	String Substr(size_t start, size_t count) const;

private:
	String(const String& s, size_t start, size_t cnt);

	size_t size_ = 0;
	size_t capacity_ = 0;
	char* data_;
};

inline String operator+(const String& lhs, const String& rhs)
{
	String result(lhs);
	result += rhs;
	return result;
}

inline String operator+(const String& lhs, char c)
{
	String result(lhs);
	result += c;
	return result;
}

inline String operator+(char c, const String& rhs)
{
	String result(1, c);
	result += rhs;
	return result;
}

inline std::ostream& operator<<(std::ostream& out, const String& str)
{
	out.write(str.Data(), str.Size());
	return out;
}
inline std::istream& operator>>(std::istream& in, String& str)
{
	str.Clear();

	in >> std::ws;

	while (in.peek() != EOF) {
		char c = static_cast<char>(in.peek());

		if (c == ' ' || c == '\n' || c == '\t' ||
			c == '\r' || c == '\v' || c == '\f') {
			break;
		}

		in.get();
		str.PushBack(c);
	}

	if (str.Empty()) {
		in.setstate(std::ios::failbit);
	}

	return in;
}