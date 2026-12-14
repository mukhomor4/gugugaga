#include <iostream>
#include <cmath>
#include <cstdint>
#include "complex.h"

double Complex::arctan(double num, double accuracy)
{
	if (num > 1.0) return  PI / 2.0 - arctan(1.0 / num, accuracy);
	if (num < -1.0) return -PI / 2.0 - arctan(1.0 / num, accuracy);
	double res = 0;
	double rem = num;
	double cur = 0;
	for(int32_t i = 1;i < MAX_ITER && std::abs(rem) >= accuracy; ++i)
	{
		cur = rem;
		rem *= (double)(((i - 1) << 1) + 1) / (double)((i << 1) + 1);
		rem *=  -num * num;
		res += cur;
	}
	return res;
}
double Complex::sin(double x, double accuracy)
{
	if (std::abs(x) < accuracy) return 0.0;
	double rem = x;
	double cur = x;
	double res = x;

	for (int32_t i = 1; i < SAME_FACTOR && std::abs(rem) > accuracy; ++i)
	{
		cur *=- (x * x) * (1.0 / (double)(2 * i) * 1.0 / (double)((2 * i) + 1));
		rem = cur;
		res += cur;
	}
	return res;
}
double Complex::cos(double x, double accuracy )
{
	double cur = 1.0; 
	double res = 1.0; 

	for (int32_t i = 1; i < SAME_FACTOR && std::abs(cur) > accuracy; ++i)
	{
		cur *= -(x * x) / ((2.0 * i - 1.0) * (2.0 * i));
		res += cur;
	}
	return res;
}

double Complex::mod_calc(double x1, double x2)
{
	double mod = my_sqrt(x1 * x1 + x2 * x2);
	return mod;
}
double Complex::my_sqrt(double num, double accuracy)
{
	uint64_t i = 0;
	memcpy(&i, &num, sizeof(double));
	i = 0x5fe6eb50c7b537a9ULL - (i >> 1);
	double x = num, next = num;
	memcpy(&x, &i, sizeof(uint64_t));
	x *= num;
	double rem = accuracy + 1;
	next = 0.5 * (x + num / x);
	while (std::abs(next - x) > accuracy)
	{
		x = next;
		next = 0.5 * (x + num / x);
	}
	return next;
}
double Complex::arg_calc(double real, double image, 
	double module)
{
	if (std::abs(image) < SAME_FACTOR) return 0;
	if (std::abs(real) < SAME_FACTOR) return PI / 2;
	double arc = arctan(image / real);
	if (real > 0) return arc;
	if (image >= 0) return PI + arc;
	return -PI + arc;
}
Complex::Complex(double _real, double _image)
{
	this->real = _real;
	this->image = _image;
}
Complex::Complex(const Complex& data) :
	real(data.real),
	image(data.image)
{
}

Complex Complex::rev() const
{
	double s = real * real + image * image;
	if (s < SAME_FACTOR) throw std::runtime_error("деление на ноль");
	Complex revers;
	double temp = real * real + image * image;
	revers.real = this->real / temp;
	revers.image = -this->image / temp;
	return revers;
}
double Complex::get_real()
{
	return this->real;
}
double Complex::get_image()
{
	return this->image;
}

Complex Complex::complex_pow(double deg)
{
	if (std::abs(deg) < SAME_FACTOR) return { 1, 0 };
	double module = std::pow(this->get_module(), deg);
	double arg = this->get_argument() * deg;
	return { cos(arg) * module, sin(arg) * module };
}
double Complex::get_module()
{
	return mod_calc(this->real, this->image);
}
double Complex::get_argument()
{
	return arg_calc(this->real, this->image, mod_calc(this->real, this->image));
}
Complex& Complex::operator=(const Complex& rhs)
{
	if (this != &rhs)
	{
		this->real = rhs.real;
		this->image = rhs.image;
	}
	return *this;
}
Complex& Complex::operator+=(const Complex& rhs)
{
	this->real += rhs.real;
	this->image += rhs.image;
	return *this;
}
Complex& Complex::operator+=(const double rhs)
{
	this->real += rhs;
	return *this;
	//this->module = mod_calc(this->real, this->image);
	//this->arg = arg_calc(this->real, this->image, this->module);
}
Complex Complex::operator+(const Complex& rhs)
{
	Complex temp(*this);
	temp += rhs;
	return temp;
}
Complex Complex::operator+(const double rhs)
{
	Complex temp(*this);
	temp += rhs;
	return temp;
}

Complex& Complex::operator-=(const Complex& rhs)
{
	this->real -= rhs.real;
	this->image -= rhs.image;
	return *this;
	//this->module = mod_calc(this->real, this->image);
	//this->arg = arg_calc(this->real, this->image, this->module);
}
Complex& Complex::operator-=(const double rhs)
{
	this->real -= rhs;
	return *this;
	//this->module = mod_calc(this->real, this->image);
	//this->arg = arg_calc(this->real, this->image, this->module);
}
Complex Complex::operator-(const Complex& rhs)
{
	Complex temp(*this);
	temp -= rhs;
	return temp;
}
Complex Complex::operator-(const double rhs)
{
	Complex temp(*this);
	temp -= rhs;
	return temp;
}

Complex& Complex::operator*=(const Complex& rhs)
{
	double temp_r = this->real * rhs.real - this->image * rhs.image;
	double temp_i = this->real * rhs.image + this->image * rhs.real;
	this->real = temp_r;
	this->image = temp_i;
	return *this;
	//this->module = mod_calc(this->real, this->image);
	//this->arg = arg_calc(this->real, this->image, this->module);
}
Complex& Complex::operator*=(const double rhs)
{
	this->real *= rhs;
	this->image *= rhs;
	return *this;
	//this->module = mod_calc(this->real, this->image);
	//this->arg = arg_calc(this->real, this->image, this->module);
}
Complex Complex::operator*(const Complex& rhs)
{
	Complex temp(*this);
	temp *= rhs;
	return temp;
}
Complex Complex::operator*(const double rhs)
{
	Complex temp(*this);
	temp *= rhs;
	return temp;
}

Complex& Complex::operator/=(const Complex& rhs)
{
	Complex revers = rhs.rev();
	*this *= revers;
	return *this;
	//this->module = mod_calc(this->real, this->image);
	//this->arg = arg_calc(this->real, this->image, this->module);
}
Complex& Complex::operator/=(const double rhs)
{
	if (std::abs(rhs) < SAME_FACTOR) throw std::runtime_error("деление на ноль");
	this->real *= 1.0 / rhs;
	this->image *= 1.0 / rhs;
	return *this;
	//this->module = mod_calc(this->real, this->image);
	//this->arg = arg_calc(this->real, this->image, this->module);
}
Complex Complex::operator/(const Complex& rhs)
{
	Complex temp(*this);
	temp /= rhs;
	return temp;
}
Complex Complex::operator/(const double rhs)
{
	Complex temp(*this);
	temp /= rhs;
	return temp;
}

Complex& Complex::operator++()
{
	++this->real;
	return *this;
}
Complex Complex::operator++(int unused)
{
	Complex temp = *this;
	++this->real;
	return temp;
}
Complex& Complex::operator--()
{
	--this->real;
	return *this;
}
Complex Complex::operator--(int unused)
{
	Complex temp = *this;
	--this->real;
	return temp;
}
Complex operator+(const double lhs, const Complex& rhs)
{
	Complex temp = rhs;
	temp.real += lhs;
	return temp;
}
Complex operator-(const double lhs, const Complex& rhs)
{
	Complex temp = rhs;
	temp.real -= lhs;
	return temp;
}
Complex operator*(const double lhs, const Complex& rhs)
{
	Complex temp ( rhs);
	temp.real *= lhs;
	temp.image *= lhs;
	return temp;
}
Complex operator/(const double lhs, const Complex& rhs)
{
	if (std::abs(lhs) < SAME_FACTOR) throw std::runtime_error("деление на ноль");
	Complex temp = rhs;
	temp.real /= lhs;
	temp.image /= lhs;
	return temp;
}
std::istream& operator>>(std::istream & out, Complex & rhs)
{
	out >> rhs.real >> rhs.image;
	return out;
}
std::ostream &operator<<(std::ostream &out, const Complex &rhs)
{
	if(rhs.image < 0.0) out << rhs.real << " - " << std::abs(rhs.image) << 'i';
	else out << rhs.real << " + " << rhs.image << 'i';
	return out;
}

