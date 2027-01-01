#include "Lin_Equation.h"
#include <cmath>
#include <sstream>

Lin_Equation::Lin_Equation(double k_, double b_) : Equation(), k(k_), b(b_) {}

Lin_Equation::Lin_Equation(const Lin_Equation& other)
    : Equation(other), k(other.k), b(other.b) {}

Lin_Equation& Lin_Equation::operator=(const Lin_Equation& other) {
    if (this != &other) {
        k = other.k;
        b = other.b;
    }
    return *this;
}

void Lin_Equation::print(std::ostream& os) const {
    os << k << "x " << ((b >= 0.0) ? "+ " : "- ") << std::abs(b);
}

void Lin_Equation::solve(std::ostream& os) const {
    if (std::abs(k) < MAX_ACCURACY) {
        os << "решений ";
        (std::abs(b) < MAX_ACCURACY) ? (os << "бесконечно много") : (os << "нет");
        return;
    }
    if (std::abs(b) < MAX_ACCURACY) { os << 0.0; return; }
    os << (-b) / k;
}

void Lin_Equation::solve(std::string& str) const {
    if (std::abs(k) < MAX_ACCURACY) {
        str = "решений ";
        str += (std::abs(b) < MAX_ACCURACY) ? "бесконечно много" : "нет";
        return;
    }
    if (std::abs(b) < MAX_ACCURACY) {
        str = std::to_string(0.0);          
        return;
    }
    str = std::to_string((-b) / k);
}
double Lin_Equation::value_at_point(double point) const {
    return k * point + b;
}

double Lin_Equation::get_b() const {
    return b;
}
double Lin_Equation::get_k() const {
    return k; 
}