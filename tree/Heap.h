#pragma once
#include<vector>
#include<functional>
#include <stdexcept>
namespace Tree {
	//最小堆或最大堆:T 为权值， E 为真正的值 第一个参数0为最小堆，1为最大堆
	template<typename T,typename E>
	class Heap
	{
		public:
			Heap();
			Heap(bool set);
			Heap(bool is_max,const std::vector<T>& a, const std::vector<E>& b);
			const E& peek() const;
			E& peek();
			E pop();
			void insert(const T& key_pos,const E& value);
			void erase(const E& pPos);
			void erase(size_t pPos);
	private:
		void shift_up(size_t pPos);
		void shift_down(size_t pPos);
		std::function<bool(T&,T&)> compare;
		bool is_max=false;
		std::vector<T> array;
		std::vector<E> val_array;
	};

	template<typename T, typename E>
	inline void Heap<T, E>::erase(size_t pPos)
	{
		std::swap(array[pPos],array[array.size()-1]);
		std::swap(val_array[pPos],array[val_array.size()-1]);
		array.pop_back();
		val_array.pop_back();
		shift_down(pPos);
	}

	template<typename T, typename E>
	inline Heap<T, E>::Heap()
	{
		if (is_max) {
			compare = [](T& a, T& b) {return a < b; };
		}
		else
		{
			compare = [](T& a, T& b) {return a > b; };
		}
	}

	template<typename T, typename E>
	inline Heap<T, E>::Heap(bool set)
		:is_max(set)
	{
		if (is_max) {
			compare = [](T& a, T& b) {return a < b; };
		}
		else
		{
			compare = [](T& a, T& b) {return a > b; };
		}
	}

	template<typename T, typename E>
	inline Heap<T, E>::Heap(bool is_max, const std::vector<T>& a, const std::vector<E>& b)
		:array(a),val_array(b)
	{
		if (a.size() != b.size()) throw std::runtime_error("数组数量不匹配");
		if (is_max) {
			compare = [](T& a, T& b) {return a < b; };
		}
		else
		{
			compare = [](T& a, T& b) {return a > b; };
		}

		size_t i = a.size()-1;
		if (i == 0 || i == -1) return;
		i = (i - 1) / 2;
		do
		{
			shift_down(i);
			i--;
		} while (i!=-1);
	}

	template<typename T, typename E>
	inline void Heap<T, E>::shift_up(size_t pPos)
	{
		if (pPos == 0) {
			return;
		}
		int parent = (pPos - 1) / 2;
		if (compare(array[parent], array[pPos])) {
			std::swap(array[parent], array[pPos]);
			std::swap(val_array[parent],val_array[pPos]);
			shift_up(parent);
		}
	}

	template<typename T, typename E>
	inline void Heap<T, E>::shift_down(size_t pPos)
	{
		int left = 2 * pPos + 1;
		int right = 2 * pPos + 2;
		int result = pPos;
		if (left < array.size() && compare(array[result], array[left])) {
			result = left;
		}
		if (right < array.size() && compare(array[result], array[right])) {
			result = right;
		}
		if (result != pPos) {
			std::swap(array[pPos],array[result]);
			std::swap(val_array[pPos],val_array[result]);
			shift_down(result);
		}
	}

	template<typename T, typename E>
	inline void Tree::Heap<T, E>::insert(const T& key_pos, const E& value)
	{
		val_array.push_back(value);
		array.push_back(key_pos);
		shift_up(val_array.size()-1);
	}
	template<typename T, typename E>
	inline void Heap<T, E>::erase(const E& pPos)
	{
		size_t i=0;
		for ( i ; i < val_array.size(); i++)
		{
			if (val_array[i] == pPos) break;
		}
		if (i != val_array.size()) {
			erase(i);
		}
	}
}

