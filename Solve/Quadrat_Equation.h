#pragma once
#include <iosfwd>
#include "Equation.h"

class Quadrat_Equation : public Equation {
private:
    double a, b, c;
public:
    Quadrat_Equation(double = 1.0, double = 0.0, double = 0.0);
    Quadrat_Equation(const Quadrat_Equation&);
    Quadrat_Equation& operator=(const Quadrat_Equation&);
    ~Quadrat_Equation() = default;

    void print(std::ostream&) const override;
    void solve(std::ostream&) const override;
    void solve(std::string&) const override;
    double value_at_point(double point) const override;
    double calc_discr() const;

    double get_a() const;
    double get_b() const;
    double get_c() const;
};