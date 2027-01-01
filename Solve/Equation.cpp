#include "Equation.h"

size_t Equation::total_count = 0;

Equation::Equation() : id(++total_count) {
}
Equation::Equation(const Equation&) : id(++total_count) {
}
size_t Equation::get_id() const { 
    return id; 
}