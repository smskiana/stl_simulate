#pragma once
#include<vector>
#include <functional>
#include"Exception/FindException.h"
namespace Tree {
	//最小堆或最大堆:第一个参数0为最小堆，1为最大堆
	template<typename T>
	class SingleHeap
	{
	public:
		SingleHeap();
		SingleHeap(bool set);
		SingleHeap(bool is_max, const std::vector<T>& a);
		const T& peek() const;
		T& peek();
		T pop();
		void insert(const T& key_pos);
		void erase(const T& pPos);
		void reset(const T& a,const T& b);
	private:
		void reset(size_t pos,const T&);
		size_t find(const T& pPos);
		void erase(size_t pPos);
		void shift_up(size_t pPos);
		void shift_down(size_t pPos);
		std::function<bool(const T&,const T&)> compare;
		bool is_max = false;
		std::vector<T> array;
	};

	template<typename T>
	inline	T& SingleHeap<T>::peek(){
		if (array.size() != 0) {
			return array.at(0);
		}
		else
		{
			throw Exception::NoFindException("没有相关信息：堆为空");
		}
	}

	template<typename T>
	inline	const T& SingleHeap<T>::peek() const {
		if (array.size() != 0) {
			return array.at(0);
		}
		else
		{
			throw Exception::NoFindException("没有相关信息：堆为空");
		}
	}

	template<typename T>
	inline void SingleHeap<T>::reset(size_t pos, const T& b)
	{
		array[pos] = b;
	}
	//仅适用于调试,非高频调用
	template<typename T>
	inline size_t SingleHeap<T>::find(const T& pPos)
	{
		std::vector<size_t> buffer;
		size_t i = 0;
		while (true)
		{
			if (pPos == array[i]) break;
			else if(compare(array[i],pPos))
			{
				if (buffer.size() == 0) {
					throw Exception::NoFindException("没有相关信息:已查询到尽头");
				}
				else
				{
					i = buffer[buffer.size() - 1];
					buffer.pop_back();
				}
			}
			else
			{
				size_t b = 2 * i + 2;
				i = 2 * i + 1;
				if (i + 1 > array.size()) {
					i = buffer[buffer.size() - 1];
					buffer.pop_back();
				}
				else
				{
					if (b + 1 < array.size()) {
						if (!compare(array[b], pPos)) {
							buffer.push_back(b);
						}
					}
				}
			}
		}
		return i;
		
	}

	template<typename T>
	inline void SingleHeap<T>::erase(size_t pPos)
	{
		std::swap(array[pPos], array[array.size() - 1]);
		array.pop_back();		
		shift_down(pPos);
	}

	template<typename T>
	inline SingleHeap<T>::SingleHeap()
	{
		compare = [](const T& a,const T& b) {return b < a; };
	}

	template<typename T>
	inline SingleHeap<T>::SingleHeap(bool set)
		:is_max(set)
	{
		if (is_max) {
			compare = [](const T& a, const T& b) {return a < b; };
		}
		else
		{
			compare = [](const T& a, const T& b) {return b < a; };
		}
	}

	template<typename T>
	inline SingleHeap<T>::SingleHeap(bool is_max, const std::vector<T>& a)
		:array(a)
	{
		if (is_max) {
			compare = [](const T& a, const T& b) {return a < b; };
		}
		else
		{
			compare = [](const T& a, const T& b) {return b < a; };
		}

		size_t i = a.size() - 1;
		if (i == 0 || i == -1) return;
		i = (i - 1) / 2;
		do
		{
			shift_down(i);
			i--;
		} while (i != -1);
	}

	template<typename T>
	inline void SingleHeap<T>::shift_up(size_t pPos)
	{
		if (pPos == 0) {
			return;
		}
		size_t parent = (pPos - 1) / 2;
		if (compare(array[parent], array[pPos])) {
			std::swap(array[parent], array[pPos]);
			shift_up(parent);
		}
	}

	template<typename T>
	inline void SingleHeap<T>::shift_down(size_t pPos)
	{
		size_t left = 2 * pPos + 1;
		size_t right = 2 * pPos + 2;
		size_t result = pPos;
		if (left < array.size() && compare(array[result], array[left])) {
			result = left;
		}
		if (right < array.size() && compare(array[result], array[right])) {
			result = right;
		}
		if (result != pPos) {
			std::swap(array[pPos], array[result]);
			shift_down(result);
		}
	}

	template<typename T>
	inline void Tree::SingleHeap<T>::insert(const T& key_pos)
	{
		array.push_back(key_pos);
		shift_up(array.size() - 1);
	}

	template<typename T>
	inline void SingleHeap<T>::erase(const T& pPos)
	{
		size_t i = 0;
		i = find(pPos);

		if (i !=array.size()) {
			erase(i);
		}
	}

	template<typename T>
	inline void SingleHeap<T>::reset(const T& a, const T& b)
	{
		size_t i = find(a);
		array[i] = b;
		if (i != 0) {
			size_t i_= (i - 1) / 2;
			if (compare(array[i_], array[i])) {
				shift_up(i);
			}
			else
			{
				shift_down(i);
			}
		}
		else
		{
			shift_down(i);
		}
	}

}

