#pragma once
#include"fake_deque.h"
namespace fake{
	template<typename T>
	class fake_queue
		:protected fake_deque<T>
	{
	public:
		fake_queue() = default;
		fake_queue(const fake_queue<T>& member)=default;
		fake_queue(const fake_deque<T>& base_other);
		fake_queue(fake_deque<T>&& member);
		~fake_queue()=default;
		void push(const T& aft);
		T pop();
		const T& peek() const;
		fake_queue<T>& operator=(const fake_queue<T>& member);
		fake_queue<T>& operator=(fake_deque<T>&& member);
	};
	template<typename T>
	inline fake_queue<T>::fake_queue(const fake_deque<T>& base_other)
		:fake_deque<T>::fake_deque(base_other)
	{
		
	}
	template<typename T>
	inline fake_queue<T>::fake_queue(fake_deque<T>&& member)
		:fake_deque<T>(std::move(member))
	{
	}
	template<typename T>
	inline void fake_queue<T>::push(const T& aft)
	{
		fake_deque<T>::push_back(aft);
	}
	template<typename T>
	inline T fake_queue<T>::pop()
	{
		return fake_deque<T>::pop_front();
	}
	template<typename T>
	inline const T& fake_queue<T>::peek() const
	{
		return fake_deque<T>::peek_front();
	}
	template<typename T>
	inline fake_queue<T>& fake_queue<T>::operator=(const fake_queue<T>& member)
	{
		fake_deque<T>::operator=(member);
		return *this;
	}
	template<typename T>
	inline fake_queue<T>& fake_queue<T>::operator=(fake_deque<T>&& member)
	{
		fake_deque<T>::operator=(std::move(member));
		return *this;
	}
}


