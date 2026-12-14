#include <iostream>
#ifndef COMPLEX_H
#define COMPLEX_H
const static double PI = 3.14159265358979323846;
const static double SAME_FACTOR = 1e-6;
const static size_t MAX_ITER = 100000;
class Complex
{
private:
	double real;
	double image;
	double arctan(double, double = SAME_FACTOR);
	double sin(double, double = SAME_FACTOR);
	double cos(double, double = SAME_FACTOR);
	double mod_calc(double, double);
	double arg_calc(double, double, double);
	double my_sqrt(double, double = SAME_FACTOR);
public:
	Complex(double= 0, double = 0);
	Complex(const Complex&);
	~Complex() = default ;
	Complex& operator= (const Complex&);
	Complex& operator+=(const Complex&);
	Complex& operator+=(const double);
	Complex  operator+ (const Complex&);
	Complex operator+  (const double);

	Complex& operator-=(const Complex&);
	Complex& operator-=(const double);
	Complex  operator- (const Complex&);
	Complex  operator-  (const double);

	Complex& operator*=(const Complex&);
	Complex& operator*=(const double);
	Complex  operator* (const Complex&);
	Complex  operator*  (const double);

	Complex& operator/=(const Complex&);
	Complex& operator/=(const double);
	Complex  operator/ (const Complex&);
	Complex  operator/ (const double);

	Complex& operator++ ();
	Complex operator++ (int unused);
	Complex& operator-- ();
	Complex operator-- (int unused);
	Complex rev() const;
	double get_module();
	double get_argument();
	double get_real();
	double get_image();
	
	
	Complex complex_pow(double);
	friend Complex operator+ (const double, const Complex&);
	friend Complex operator* (const double, const Complex&);
	friend Complex operator- (const double, const Complex&);
	friend Complex operator/ (const double, const Complex&);
	friend std::istream& operator>>(std::istream&, Complex&);
	friend std::ostream& operator<<(std::ostream&, const Complex&);
	// = constructor
	// /-*/+
	// sqrt
	// pow
};
#endif