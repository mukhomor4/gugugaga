#include "Quadrat_Equation.h"
#include <cmath>
#include <sstream>

double Quadrat_Equation::calc_discr() const {
    return b * b - 4.0 * a * c;
}

Quadrat_Equation::Quadrat_Equation(double a_, double b_, double c_)
    : Equation(), a(a_), b(b_), c(c_) {
    if (std::abs(a_) < MAX_ACCURACY)
        throw "Старший коэффициент не может быть нулём";
}

Quadrat_Equation::Quadrat_Equation(const Quadrat_Equation& other)
    : Equation(other), a(other.a), b(other.b), c(other.c) {}

Quadrat_Equation& Quadrat_Equation::operator=(const Quadrat_Equation& other) {
    if (this != &other) {
        a = other.a; b = other.b; c = other.c;
    }
    return *this;
}

void Quadrat_Equation::print(std::ostream& os) const {
    os << a << "x^2 " << ((b >= 0.0) ? "+ " : "- ") << std::abs(b) << " x " << ((c >= 0.0) ? "+ " : "- ") << std::abs(c);
}

void Quadrat_Equation::solve(std::ostream& os) const {
    double d = calc_discr();
    double delim = 2 * a;
    if (d < 0.0) {
        os << "Нигодяйское уравнение! (нет действительных корней)";
        return;
    }
    double sq = std::sqrt(d);
    if (std::abs(sq) < MAX_ACCURACY) {
        os << (-b) / delim;
    } else {
        os << "первый корешок: " << (-b + sq) / delim
           << ", второй корешок: " << (-b - sq) / delim;
    }
}
void Quadrat_Equation::solve(std::string& str) const {
    double d = calc_discr();
    double delim = 2 * a;
    if (d < 0.0) {
        str = "Нигодяйское уравнение!";
        return;                      
    }
    double sq = std::sqrt(d);
    if (std::abs(sq) < MAX_ACCURACY) {
        str = std::to_string((-b) / delim);
    } else {
        str = "первый корешок: ";
        str += std::to_string((-b + sq) / delim);
        str += " второй корешок: ";
        str += std::to_string((-b - sq) / delim);
    }
}

double Quadrat_Equation::value_at_point(double point) const {
    return a * (point * point) + b * point + c;
}

double Quadrat_Equation::get_a() const{
    return a;
}
double Quadrat_Equation::get_b() const{
    return b;
}
double Quadrat_Equation::get_c() const{
    return c;
}