#pragma once
#include <iosfwd>
#include <string>
#include <cstddef>

class Equation {
protected:
    size_t id;
    static size_t total_count;
public:
    constexpr static double MAX_ACCURACY = 0.00001;

    Equation();
    Equation(const Equation&);
    Equation& operator=(const Equation&) = delete;
    virtual ~Equation() = default;

    size_t get_id() const;
    virtual void print(std::ostream&) const = 0;
    virtual void solve(std::ostream&) const = 0;
    virtual void solve(std::string&) const = 0;
    virtual double value_at_point(double) const = 0;
};