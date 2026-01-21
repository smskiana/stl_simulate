#pragma once
#include<stdexcept>
class TreeExpectation :
    public std::runtime_error
{
public:
    TreeExpectation(const char* c):runtime_error(c){

    }

};

