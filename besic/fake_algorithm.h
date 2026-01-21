#pragma once
#include <type_traits>
#include"fake_string.h"
#include<functional>
namespace fake{
	template<typename T>
	bool greater = [](T a, T b) {return *a >= *b; };
	template<typename T>
	bool compare(T a, T b) {
		return *a >= *b;
	}
	template<typename T>
	constexpr std::remove_reference_t<T>&& move(T&& t) noexcept;
	constexpr size_t factorial(size_t t) noexcept; 
	template<typename T>
	size_t fake_kmpSearch(const fake_vocter<T>& text,const fake_vocter<T>& partter);
	template<typename T>
	size_t fake_kmpSearch_op(const fake_vocter<T>& text, const fake_vocter<T>& partter);
	// int可能有点小，但int有点小又不太可能
	template<typename T>
	fake_vocter<int> get_next(const fake_vocter<T>& pa);
	template<typename T>
	fake_vocter<int> get_next_op(const fake_vocter<T>& pa);
	template<typename T>
	constexpr std::remove_reference_t<T>&& move(T&& t) noexcept
	{
		return static_cast<std::remove_reference_t<T>&&>(t);
	}
	template<typename Iterator>
	void sort(Iterator& begin,Iterator& End,bool (&func)(Iterator,Iterator)) 
	{
		Iterator buffer = begin;
		Iterator right = begin-1, left = End-1;
		while (right<left)
		{
			while (func(buffer, right)) right++;
			while (func(left, buffer)) left--;
			auto buffer = std::move(*right);
			*right = std::move(*left);
			*left = std::move(buffer);
		}
		auto buf = std::move(*right);
		*buffer = std::move(buf);
		*right = std::move(*buffer);
		sort(begin,left,func);
		sort(++right,End,func);
	}
	template<typename Iterator>
	void sort(Iterator begin,Iterator End)
	{
		Iterator buffer = begin;
		Iterator right = begin - 1, left = End - 1;
		while (right != left)
		{
			while (right != left&&*buffer>=*right) right++;
			while (right != left&&*left >= *buffer) left--;
			auto buffer = *right;
			*right = std::move(*left);
			*left = buffer;
		}
		auto buf = *right;
		*buffer =buf;
		*right = *buffer;
		sort(begin, left);
		sort(++right, End);
	}	
	template<typename T>
	size_t fake_kmpSearch(const fake_vocter<T>& text,const fake_vocter<T>& partter)
	{
		if (text.size() < partter.size()) return text.size();
		if (!partter.size()) throw std::runtime_error("致命错误：比较字符串为空!!");
		fake_vocter<int> next = get_next(partter);
		int n = partter.size(),m = text.size();
		int i = -1, j = -1;
		while (j<n&&i<m)
		{
			if (j == -1 || text[i] == partter[j]) {
				j++; i++;		
			}
			else
			{
				j = next[j];
			}
		}
		if (j==n) {
			return static_cast<size_t>(i - j);
		}	
		return m;
	}
	template<typename T>
	size_t fake_kmpSearch_op(const fake_vocter<T>& text, const fake_vocter<T>& partter)
	{
		if (text.size() < partter.size()) return text.size();
		if (!partter.size()) throw std::runtime_error("致命错误：比较字符串为空!!");
		fake_vocter<int> next = get_next_op(partter);
		int n = partter.size(), m = text.size();
		int i =m-1, j = n-1;
		while (j < n && i < m)
		{
			if (j == n || text[i] == partter[j]) {
				j--; i--;
			}
			else
			{
				j = next[j];
			}
		}
		if (j<0)
			return static_cast<size_t>(i - j);
		else
			return m;
	}
	template<typename T>
	fake_vocter<int> get_next(const fake_vocter<T>& pa)
	{
		fake_vocter<int> next(pa.size(), 0);
		next[0] = -1;
		int j = 0, k = -1;
		while (j<pa.size()-1)
		{
			if (k == -1 || pa[j] == pa[k]) {
				++j; ++k;
				if (pa[j] == pa[k])
					next[j] = next[k];
				else
					next[j] = k;
			}
			else
			{
				k = next[k];
			}
		}
		return next;
	}
	template<typename T>
	fake_vocter<int> get_next_op(const fake_vocter<T>& pa)
	{
		fake_vocter<int> next(pa.size(), 0);
		next[0] = pa.size();
		int j = pa.size()-1, k = pa.size();
		while (j < pa.size())
		{
			if (k == pa.size() || pa[j] == pa[k]) {
				--j; --k;
				if (pa[j] == pa[k])
					next[j] = next[k];
				else
					next[j] = k;
			}
			else
			{
				k = next[k];
			}
		}
		return next;
	}
	bool is_number(const fake::fake_string& str);
	bool is_cal_operator(char c);
	inline bool is_single_number(char root) 
	{
		return (root > '0' - 1) && (root < '9' + 1);
	}
	inline bool is_alphabet(char root)
	{
		return (root < 'Z' - 1) && (root > 'A' + 1) || (root > 'a' - 1) && (root < 'z' + 1);
	}
}


