#ifndef VECTOR_CPP
#define VECTOR_CPP
#include "vector.h"
#include <utility>
#include <algorithm>
#include <stdexcept>
#include <cstdint>
#include <cmath>
#include <ostream>


template<typename T>
int64_t Vector<T>::total_count = 1;

template<typename T>
int64_t Vector<T>::nearest_two_degree(const int64_t num)
{
    if (num <= 1) return 1;
    return 1LL << ((int64_t)(std::log2(static_cast<double>(num - 1))) + 1LL);
}

template<typename T>
void Vector<T>::reallocate(size_t new_capacity)
{
    if (new_capacity == capacity) return;
    T* buf = (new_capacity == 0) ? nullptr : new T[new_capacity];
    const size_t count = std::min(size, new_capacity);
    for (size_t i = 0; i < count; ++i)
        buf[i] = ptr[i];
    delete[] ptr;
    ptr = buf;
    capacity = new_capacity;
    if (size > new_capacity) size = new_capacity;
}

template<typename T>
Vector<T>::Vector(const int64_t cap)
    : ptr(nullptr), size(0), capacity(0), id(++total_count)
{
    if (cap < 0)
        throw "размер некорректный!";
    capacity = static_cast<size_t>(cap);
    ptr = (capacity != 0) ? new T[capacity] : nullptr;
    for (int64_t i = 0; i < capacity; ++i)
    {
        ptr[i] = 0;
    }
}

template<typename T>
Vector<T>::Vector(const Vector<T>& data)
    : ptr(data.capacity ? new T[data.capacity] : nullptr),
    size(data.size),
    capacity(data.capacity),
    id(++total_count)
{
    std::copy(data.ptr, data.ptr + data.size, ptr);
}

template<typename T>
Vector<T>::Vector(Vector<T>&& temp) noexcept
    : ptr(temp.ptr),
    size(temp.size),
    capacity(temp.capacity),
    id(++total_count)
{
    temp.ptr = nullptr;
    temp.size = 0;
    temp.capacity = 0;
}

template<typename T>
Vector<T>::~Vector()
{
    if (ptr) {
        delete[] ptr;
        ptr = nullptr;
    }
}

template<typename T>
Vector<T>& Vector<T>::operator=(const Vector<T>& rhs)
{
    if (this != &rhs) {
        T* new_ptr = rhs.capacity ? new T[rhs.capacity] : nullptr;
        std::copy(rhs.ptr, rhs.ptr + rhs.size, new_ptr);
        delete[] ptr;
        ptr = new_ptr;
        size = rhs.size;
        capacity = rhs.capacity;
    }
    return *this;
}

template<typename T>
Vector<T>& Vector<T>::operator=(Vector<T>&& rhs) noexcept
{
    if (this == &rhs) return *this;
    if(ptr)
        delete[] ptr;
    ptr = rhs.ptr;
    size = rhs.size;
    capacity = rhs.capacity;
    rhs.size = 0;
    rhs.capacity = 0;
    rhs.ptr = nullptr;
    return *this;
}

template<typename T>
const T& Vector<T>::operator[](size_t index) const
{
    if (index >= size || index < 0) {
        throw "индекс вне диапазона";
    }
    return ptr[index];
}

template<typename T>
T& Vector<T>::operator[](size_t index)
{
    if (index >= size || index < 0) {
        throw "индекс вне диапазона";
    }
    return ptr[index];
}

template<typename T>
Vector<T>& Vector<T>::push_back(const T& data)
{
    if (size == capacity) {
        reallocate(capacity == 0 ? 1 : capacity * 2);
    }
    ptr[size++] = data;
    return *this;
}

template<typename T>
Vector<T>& Vector<T>::push_front(const T& data)
{
    if (size == capacity)
        reallocate(capacity == 0 ? 1 : capacity * 2);
    for (size_t i = size; i > 0; --i) {
        ptr[i] = ptr[i - 1];
    }
    ptr[0] = data;
    ++size;
    return *this;
}

template<typename T>
int64_t Vector<T>::find(const T& value) const
{
    for (size_t i = 0; i < size; ++i)
        if (ptr[i] == value) return static_cast<int64_t>(i);
    return -1;
}

template<typename T>
std::ostream& operator<<(std::ostream& out, const Vector<T>& rhs)
{
    out << '[';
    for (size_t i = 0; i < rhs.size - 1; ++i) {
        out << rhs.ptr[i] << ',';
    }
    out << rhs.ptr[i-1];
    return out << ']';
}

template<typename T>
void Vector<T>::reserve(size_t n)
{
    if (n <= capacity) return;
    reallocate(nearest_two_degree(n));
}

template<typename T>
void Vector<T>::shrink_to_fit()
{
    if (capacity == size) return;
    reallocate(nearest_two_degree(capacity));
}

template<typename T>
const T& Vector<T>::front() const
{
    if (size == 0)
        throw "пустой вектор";
    return ptr[0];
}

template<typename T>
T& Vector<T>::front()
{
    if (size == 0)
        throw "пустой вектор";
    return ptr[0];
}

template<typename T>
const T& Vector<T>::back() const
{
    if (size == 0)
        throw "пустой вектор";
    return ptr[size - 1];
}

template<typename T>
T& Vector<T>::back()
{
    if (size == 0)
        throw "пустой вектор";
    return ptr[size - 1];
}

template<typename T>
const T* Vector<T>::data() const noexcept
{
    if(ptr == nullptr){
        return nullptr;
    }
    const T* data = new T[size];
    for(int i = 0; i < size; ++i){
        data[i] = ptr[i];
    }
    return data;
}

template<typename T> 
T* Vector<T>::data() noexcept
{
    if(ptr == nullptr){
        return nullptr;
    }
    T* data = new T[size];
    for(int i = 0; i < size; ++i){
        data[i] = ptr[i];
    }
    return data;
}
template<typename T> 
inline int64_t Vector<T>::get_id() const{
        return id;
}
template<typename T> 
inline int64_t Vector<T>::get_total_count() const{
    return total_count;
}
template<typename T> 
inline size_t Vector<T>::get_size() const{
    return size;
}
template<typename T> 
inline size_t Vector<T>::get_capacity() const{
    return capacity;
}
#endif