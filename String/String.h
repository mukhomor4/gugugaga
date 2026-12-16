#ifndef STRING_H
#define STRING_H
#include <cstddef>
#include <iosfwd>
class String
{
private:
    static const size_t npos = static_cast<size_t>(-1);
    const char* empty_str = "\0";
	char* data;
	size_t size;
	size_t capacity;
    void resize(char*&, size_t&, const size_t);
public:
	String(const size_t = 1);
    String(const String&) noexcept;
    String(String&&) noexcept;
    String& operator=(String&&) noexcept;
    String& operator=(const String&) noexcept;
    const char& operator[](const size_t) const;
    char& operator[](const size_t);
    String& operator=(const char*) noexcept;
    ~String();
    void clear();
    char& front();
    const char& front() const;
    char& back();
    const char& back() const;
    bool empty() const;
    void reserve(const size_t);
    void shrink_to_fit();
    size_t length();
    String& operator+=(const String& rhs);
    String& operator+=(const char* rhs);
    String& operator+=(char ch);
    String operator+(const String& rhs) const;
    String operator+(const char* rhs) const;
    String operator+(char ch) const;
    const char* c_str() const;
    friend std::ostream& operator<<(std::ostream&,const String&);
    friend std::istream& operator>>(std::istream& in, String& str);
};
#endif
