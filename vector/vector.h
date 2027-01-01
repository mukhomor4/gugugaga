#ifndef VECTOR_H
#define VECTOR_H
#include <cstdint>
#include <cstddef>
#include <iosfwd>

template<typename T>
class Vector
{
private:
    T* ptr;
    size_t size;
    size_t capacity;
    int64_t id;                       
    static int64_t total_count;      
    void reallocate(size_t newCapacity);
    static int64_t nearest_two_degree(int64_t num);
public:
    Vector(int64_t = 4);
    Vector(const Vector&);
    Vector(Vector&&) noexcept;
    ~Vector();
    Vector<T>& operator=(const Vector&);
    Vector<T>& operator=(Vector&&) noexcept;
    const T& operator[](size_t) const;
    T& operator[](size_t);
    Vector<T>& push_back(const T&);
    Vector<T>& push_front(const T&);
    int64_t find(const T&) const;
    void reserve(size_t n);
    void shrink_to_fit();
    const T& front() const;
    T& front();
    const T& back() const;
    T& back();
    const T* data() const noexcept;
    T* data() noexcept;
    inline int64_t get_id() const;
    
    inline int64_t get_total_count() const;
    inline size_t get_size() const;
    inline size_t get_capacity() const;
    template<typename T>
    friend std::ostream& operator<<(std::ostream&, const Vector<T>&);

    
};
#include "vector.cpp"
#endif