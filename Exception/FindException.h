#pragma once
#include<stdexcept>
namespace Exception {
class NoFindException:
	public std::runtime_error
{
public:
	NoFindException(const char* c):runtime_error(c) {

	}
};
}

