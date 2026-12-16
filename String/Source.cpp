#include "String.h"
#include <iostream>

int main()
{
	String str;

	str = "sd";
	String a(str);
	std::cout << str << ' ' << a;
	return 0;
}