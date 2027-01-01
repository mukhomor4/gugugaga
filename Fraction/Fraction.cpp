#include "Fraction.h"

int32_t my_gcd(int32_t a, int32_t b) 
{
	char sign
	int32_t gd = 0;
	if (a == b) return a;
	if (a > b) std::swap(a, b);
	while (a)
	{
		b %= a;
		std::swap(a, b);
	}
	return b;
}
void Fraction::reduce() noexcept
{
	int32_t gcd = my_gcd(numerator, denominator);
	if (gcd != 1)
	{
		numerator /= gcd;
		denominator /= gcd;
	}
}
Fraction::Fraction(int32_t _numerator, int32_t _denominator)
{
	if (_denominator == 0) throw "на ноль делить очень-очень плохо";
	numerator = _numerator;
	denominator = _denominator;
	reduce();
}
Fraction::Fraction(const Fraction& rhs) : denominator (rhs.denominator),
numerator (rhs.numerator)
{
}
Fraction::~Fraction()//деструктор 
{
}
int32_t Fraction::get_numerator() const noexcept
{
	return numerator;
}
int32_t Fraction::get_denominator() const noexcept
{
	return denominator;
}
void Fraction::set_denominator(const int32_t  new_denominator)
{
	if(new_denominator == 0) throw "на ноль делить очень-очень плохо";
	denominator = new_denominator;
	reduce();
}
void Fraction::set_numerator(const int32_t new_numerator) noexcept
{
	numerator = new_numerator;
	reduce();
}
Fraction& Fraction::operator=(const Fraction& rhs)
{
	if (this != &rhs)
	{
		this->denominator = rhs.denominator;
		this->numerator = rhs.numerator;
	}
	return *this;
}
Fraction& Fraction::operator+=(const Fraction& rhs)
{
	numerator = numerator * rhs.denominator + rhs.numerator * denominator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}
Fraction& Fraction::operator+=(const int32_t rhs)
{
	numerator = numerator + rhs * denominator;
	denominator *= rhs;
	reduce();
	return *this;
}
Fraction Fraction::operator+(const Fraction& rhs)
{
	Fraction temp(*this);
	temp += rhs;
	temp.reduce();
	return temp;
}
Fraction Fraction::operator+(const int32_t rhs)
{
	Fraction temp(*this);
	temp += rhs;
	temp.reduce();
	return temp;
}
Fraction& Fraction::operator++()
{
	this->numerator += this->denominator;
	//reduce()
	//a / b + 1 = a + b / b
	return *this;
}
Fraction Fraction::operator++(int32_t unused)
{
	Fraction cpy = *this;
	this->numerator += this->denominator;
	return cpy;
}

Fraction& Fraction::operator-=(const Fraction& rhs)
{
	numerator = numerator * rhs.denominator - rhs.numerator * denominator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}
Fraction& Fraction::operator-=(const int32_t rhs)
{
	numerator = numerator - rhs * denominator;
	denominator *= rhs;
	reduce();
	return *this;
}
Fraction Fraction::operator-(const Fraction& rhs)
{
	Fraction temp(*this);
	temp -= rhs;
	temp.reduce();
	return temp;
}
Fraction Fraction::operator-(const int32_t rhs)
{
	Fraction temp(*this);
	temp -= rhs;
	temp.reduce();
	return temp;
}
Fraction& Fraction::operator--()
{
	this->numerator -= this->denominator;
	//reduce()
	//a / b + 1 = a + b / b
	return *this;
}
Fraction Fraction::operator--(int32_t unused)
{
	Fraction cpy = *this;
	this->numerator -= this->denominator;
	return cpy;
}

Fraction& Fraction::operator*=(const Fraction& rhs)
{
	numerator *= rhs.numerator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}
Fraction& Fraction::operator*=(const int32_t rhs)
{
	numerator *= rhs;
	reduce();
	return *this;
}
Fraction Fraction::operator*(const Fraction& rhs)
{
	Fraction temp(*this);
	temp *= rhs;
	temp.reduce();
	return temp;
}
Fraction Fraction::operator*(const int32_t rhs)
{
	Fraction temp(*this);
	temp *= rhs;
	temp.reduce();
	return temp;
}

Fraction Fraction::inverse()
{
	if (this->numerator == 0) throw "полный ай-яй-яй";
	Fraction cpy = *this;
	std::swap(cpy.denominator, cpy.numerator);
	return cpy;
}

Fraction& Fraction::operator/=(const Fraction& rhs)
{
	Fraction cpy = rhs;
	cpy = cpy.inverse();
	*this *= cpy;
	reduce();
	return *this;
}
Fraction int_to_Fraction(const int32_t num)
{
	Fraction res = { num, 1 };
}
Fraction& Fraction::operator/=(const int32_t rhs)
{
	this->denominator *= rhs;
	reduce();
	return *this;
}
Fraction Fraction::operator/(const Fraction& rhs)
{
	Fraction temp(*this);
	temp /= rhs;
	temp.reduce();
	return temp;
}
Fraction Fraction::operator/(const int32_t rhs)
{
	Fraction temp(*this);
	temp /= rhs;
	temp.reduce();
	return temp;
}
std::ostream& operator<<(std::ostream& out, const Fraction& rhs)
{
	out << rhs.numerator << " / " << rhs.denominator;
	return out;
}
Fraction operator+(int32_t lhs, const Fraction& rhs)
{
	Fraction temp = rhs;
	temp += lhs;
	return lhs;
}
