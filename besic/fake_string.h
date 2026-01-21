#pragma once
#include "fake_vocter.h"
#include<iostream>
#include<fstream>
namespace fake{
    class fake_string :
        public fake_vocter<char>
    {
    public:
        constexpr static size_t NO_EXIST = std::numeric_limits<size_t>::max();
        friend std::ostream& operator<<(std::ostream& out,const fake_string& str);
        friend std::istream& operator>>(std::istream& in,fake_string& str);
        fake_string() = default;
        fake_string(const char* p);
        fake_string(const fake_string& str);
        fake_string(fake_string&& str) noexcept;
        fake_string(std::initializer_list<char> init);
        fake_string(const char * begin, const char * End);
        ~fake_string();
        fake::fake_string substr(size_t begin, size_t lenght) const;
        char get(size_t pPos)const;
        size_t cycFind(char c) const;
        size_t cycFind(const fake_string& str) const;
        size_t find_first_of(char c) const;
        size_t find_first_of(const fake_string & str) const;
        size_t find_last_of(char c) const;
        size_t find_last_of(const fake_string & str)const;
        size_t count(char c) const;
        void get_line(std::istream& in);
        void reset();
        void reverse();
        size_t size() const;
        void insert(size_t pPos, char aft);
        const char* c_str() const;
        void push_back(const fake_string& aft);
        void push_back(const char& aft);
        bool operator==(fake_string& str) const;
        bool operator>=(fake_string&) const;
        bool operator<=(fake_string&) const;
        bool operator<(fake_string&) const; 
        bool operator>(fake_string&)const;
        fake_string& operator=(fake_string&&) noexcept;
        fake_string& operator=(const fake_string&);
    };
    std::ostream& operator<<(std::ostream& out,const fake_string& str);
    std::istream& operator>>(std::istream& in,fake_string& str);
}


