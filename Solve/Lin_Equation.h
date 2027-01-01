#pragma once
#include "Equation.h"
#include <iostream>
#include <string>

class Lin_Equation : public Equation {
public:
    Lin_Equation(double = 0.0, double = 0.0);
    Lin_Equation(const Lin_Equation&);
    Lin_Equation& operator=(const Lin_Equation&);
    ~Lin_Equation() = default;

    void print(std::ostream&) const override;
    void solve(std::ostream&) const override;
    void solve(std::string&) const override;
    double value_at_point(double) const override;

    double get_k() const;
    double get_b() const;
private:
    double k;
    double b;
};