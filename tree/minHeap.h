#pragma once
#include<vector>
#include <memory>
#include<iostream>
#include<cmath>

namespace Tree {
	template<typename T>
	class minHeap;
	template<typename T>
	std::ostream& operator<<(std::ostream& out, const minHeap<T>& heap);

	template<typename T>
	class minHeap
	{
		friend std::ostream& operator<<<T>(std::ostream& out, const minHeap<T>& heap);
	public:	
		using iterator = typename std::vector<T>::iterator;//使用 vector 的迭代器
		minHeap() = default;
		minHeap(const minHeap& other)=default;
		minHeap& operator=(const minHeap&) = default; 
		minHeap& operator=(minHeap&&) = default; 
		minHeap(minHeap&& other);
		minHeap(const std::vector<T>&);
		minHeap(std::vector<T>&&);
		bool is_Empty() const;
		void insert(T&& bef);	
		typename iterator root_pos();
		void erase(iterator pPos);
	private:
		iterator get_right_child_pos(iterator pPos);
		iterator get_left_child_pos(iterator pPos);
		iterator get_parent_pos(iterator pPos);
		void sort();
		void shift_up(iterator& pPos);
		void shift_down(iterator Node);
		int align=4;
		std::vector<T> array;
	};

	template<typename T>
	inline void minHeap<T>::sort()
	{
		if (array.size()) {
			
			iterator pPos = get_parent_pos(array.end()-1);
			while (pPos!=array.end())
			{
				shift_down(pPos);
				pPos--;
			}
		}
	}

	template<typename T>
	inline void minHeap<T>::shift_down(iterator Node)
	{
		iterator left = get_left_child_pos(Node);
		iterator right = get_right_child_pos(Node);
		iterator smallest = Node;

		// 比较左子节点
		if (left < array.end() && *smallest> *left) {
			smallest = left;
		}
		// 比较右子节点
		if (right < array.end() && *smallest> *right) {
			smallest = right;
		}

		// 若需要交换，则继续下滤
		if (smallest != Node) {
			std::swap(*Node, *smallest);
			shift_down(smallest);
		}
	}

	template<typename T>
	inline minHeap<T>::minHeap(minHeap&& other) 
		:array(std::move(other.array)),
		align(other.align)
	{

	}

	template<typename T>
	inline minHeap<T>::minHeap(const std::vector<T>& a)
		:array(a)
	{
		sort();
	}

	template<typename T>
	inline minHeap<T>::minHeap(std::vector<T>&& a)
		:array(std::move(a))
	{
		sort();
	}

	template<typename T>
	inline typename minHeap<T>::iterator minHeap<T>::get_right_child_pos(iterator pPos)
	{
		if (pPos == array.end())return array.end();
		iterator buf =pPos+2+(pPos - array.begin());
		if (buf>= array.end()) {
			return array.end();
		}
		return buf;
	}

	template<typename T>
	inline typename minHeap<T>::iterator minHeap<T>::get_left_child_pos(iterator pPos)
	{
		if (pPos == array.end())return array.end();
		iterator buf = pPos + 1 + (pPos - array.begin());
		if (buf >= array.end()) {
			return  array.end();
		}
		return buf;
	}

	template<typename T>
	inline typename minHeap<T>::iterator minHeap<T>::get_parent_pos(iterator pPos)
	{
		if (pPos == array.end())return array.end();
		size_t current_index = pPos - array.begin();
		if (current_index == 0) {
			return array.end(); // 根节点无父节点
		}
		size_t parent_index = (current_index - 1) / 2;
		return array.begin() + parent_index;
	}

	template<typename T>
	inline bool minHeap<T>::is_Empty() const
	{
		return !array.size();
	}

	template<typename T>
	void minHeap<T>::shift_up(iterator& pPos)
	{
		if (pPos == array.end()) return;
		while (pPos != array.begin()) {
			iterator parent = get_parent_pos(pPos);
			if (parent == array.end()) return;
			if (*parent>*pPos) {
				std::swap(*pPos, *parent);
				pPos = parent;
			}
			else {
				break;
			}
		}
		shift_up(pPos);
	}

	template<typename T>
	inline void minHeap<T>::insert(T&& bef)
	{
		array.push_back(std::move(bef));
		iterator pPos = array.end() - 1;
		while (pPos != array.begin()) {
			iterator parent = get_parent_pos(pPos);
			if (*parent > *pPos) {
				std::swap(*pPos, *parent);
				pPos = parent;
			}
			else {
				break;
			}
		}
	}
	template<typename T>
	inline typename minHeap<T>::iterator minHeap<T>::root_pos()
	{
		return array.begin();
	}

	template<typename T>
	inline void minHeap<T>::erase(iterator pPos)
	{
		if (pPos >= array.end() || pPos<array.begin())throw std::exception();
		if (pPos!= array.end()-1) {
			std::swap(*pPos,*(array.end()-1));
			array.pop_back();
			shift_down(pPos);
			return;
		}		
		array.pop_back();
		return;
	}
	
	template<typename T>
	std::ostream& operator<<(std::ostream& out, const minHeap<T>& heap)
	{
		
		size_t floor = log(heap.array.size()) / log(2) + 1;
		size_t deskback = pow(2, floor-1);
		size_t aft=0;

		for (size_t i = 0; i < heap.array.size(); i++)
		{
			out << *(heap.array[i].bef)<<" ";
		}
		out<<std::endl << std::endl;
		for (size_t i = 0; i < heap.array.size(); i=i*2+1,deskback/=2)
		{
			for (size_t t = 0; t < (deskback - 1) * heap.align; t++)
			{
				out << " ";
			}
			for (size_t n = 0; n < i+1 && (n+i) < heap.array.size(); n++)
			{
				out << heap.array[n+i];
				for (size_t m = 0; m < (2 * deskback - 1) * heap.align; m++)
				{
					out << " ";
				}
			}

			for (size_t k = 0; k < floor-i&&floor-i<=floor; k++)
			{
				out << std::endl;
			}		
		}
		out << std::endl;
		return out;
	}

}

