#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstddef>
#include <cstring>
#include <algorithm>
#include "String.h"

static void reallocate(char*& arr, size_t& capacity, size_t newCapacity)
{
    if (newCapacity == capacity) return;

    char* buf = new char[newCapacity];
    size_t copyCount = std::min(newCapacity, capacity);
    for (size_t i = 0; i < copyCount; ++i) {
        buf[i] = arr[i];
    }
    delete[] arr;
    arr = buf;
    capacity = newCapacity;
}
String::String(const size_t length)
    : data(new char[length + 1]),
    size(0ULL),
    capacity(length + 1)
{
    data[0] = '\0';
}
String::String(const String& rhs) noexcept
    : data(new char[rhs.capacity]),
    size(rhs.size),
    capacity(rhs.capacity)
{
    std::copy(rhs.data, rhs.data + rhs.size + 1, data);
}
String::String(String&& temp) noexcept
    : data(temp.data),
    size(temp.size),
    capacity(temp.capacity)
{
    temp.data = nullptr;
    temp.size = 0;
    temp.capacity = 0;
}

String::~String()
{
    delete[] data;
}

void String::clear()
{
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}
char& String::front(){ 
    return data[0]; 
}
const char& String::front() const { 
    return data[0]; 
}

char& String::back() { 
    return data[size ? size - 1 : 0]; 
}
const char& String::back() const {
    return data[size ? size - 1 : 0]; 
}


String& String::operator=(String&& temp) noexcept
{
    if (this != &temp) {
        delete[] data;
        data = temp.data;
        size = temp.size;
        capacity = temp.capacity;
        temp.data = nullptr;
        temp.size = 0;
        temp.capacity = 0;
    }
    return *this;
}

String& String::operator=(const String& rhs) noexcept
{
    if (this != &rhs) {
        char* newData = new char[rhs.capacity];
        std::copy(rhs.data, rhs.data + rhs.size + 1, newData);
        delete[] data;
        data = newData;
        size = rhs.size;
        capacity = rhs.capacity;
    }
    return *this;
}

String& String::operator=(const char* rhs) noexcept
{
    size_t len = std::strlen(rhs);
    if (len + 1 > capacity) {
        reallocate(data, capacity, len + 1);
    }
    std::copy(rhs, rhs + len + 1, data); 
    size = len;
    return *this;
}

const char& String::operator[](const size_t idx) const
{
    return data[idx];
}

char& String::operator[](const size_t idx)
{
    return data[idx];
}

bool String::empty() const
{
    return size == 0ULL;
}

void String::reserve(const size_t count)
{
    if (count > capacity) {
        reallocate(data, capacity, count);
    }
}

void String::shrink_to_fit()
{
    if (size + 1 < capacity) {
        reallocate(data, capacity, size + 1);
    }
}
size_t String::length()
{
    return this->size;
}
const char* String::c_str() const
{
    return (this->data) ? (this->data) : "";
}

std::ostream& operator<<(std::ostream& out, const String& str)
{
    out << str.c_str();
    return out;
}
std::istream& operator>>(std::istream& in, String& str)
{
    str.clear();
    char ch;
    while (in.get(ch) && ch != ' ' && ch != '\n' && ch != '\t')
        str += ch;
    return in;
}
String& String::operator+=(const String& rhs)
{
    if (rhs.size == 0) return *this;
    if (size + rhs.size + 1 > capacity)
        reallocate(data, capacity, size + rhs.size + 1);
    std::copy(rhs.data, rhs.data + rhs.size + 1, data + size);
    size += rhs.size;
    return *this;
}

String& String::operator+=(const char* rhs)
{
    if (!rhs) return *this;
    size_t len = std::strlen(rhs);
    if (len == 0) return *this;
    if (size + len + 1 > capacity)
        reallocate(data, capacity, size + len + 1);
    std::copy(rhs, rhs + len + 1, data + size);
    size += len;
    return *this;
}

String& String::operator+=(char ch)
{
    if (size + 2 > capacity)
        reallocate(data, capacity, size + 2);
    data[size] = ch;
    data[size + 1] = '\0';
    ++size;
    return *this;
}

String String::operator+(const String& rhs) const
{
    String temp(*this);
    temp += rhs;
    return temp;
}
String String::operator+(const char* rhs) const
{
    String temp(*this);
    temp += rhs;
    return temp;
}
String String::operator+(char ch) const
{
    String temp(*this);
    temp += ch;
    return temp;
}
