#include "vector.h"
#include <iostream>
int main()
{
	Vector<int> a;
	for (int i = 0; i < 3; ++i)
	{
		a.push_back(i);
	}
	std::cout << a;
	return 0;
}