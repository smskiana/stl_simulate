#include "fake_algorithm.h"
using namespace fake;

constexpr size_t fake::factorial(size_t t) noexcept
{
	return size_t();
}

bool fake::is_number(const fake::fake_string& str)
{
	size_t n = str.size();
	if (!n) return true;
	int nums = 0;
	for (size_t i = 0; i < n; i++)
	{
		if ('.' == str[i]) {
			if (nums < 1) { nums++; continue; }
			else return false;
		}
		if (!isdigit(str[i])) return false;
	}
	return true;
}

bool fake::is_cal_operator(char c)
{
	switch (c)
	{
	case '-':
	case '+':
	case'*':
	case'/':
	case'^':
	case'(':
	case')':
		return true;
		break;
	default:
		return false;
		break;
	}
}
