#pragma once
#include<new>
#include<stdexcept>
namespace fake{
	template<typename T>
	class fake_stack
	{
	private:
		const short  default_num =5;
		T* data;
	protected:
		size_t m_size;
		size_t m_capacity;
	public:
		fake_stack();
		fake_stack(const fake_stack& t);
		fake_stack(fake_stack&& t);

		void push(const T&);
		void push(T&&);
		void forward_reserve(size_t m_capacity);
		T&& pop();
		T peek() const;
		bool is_empty() const;
		size_t size();

	};

	template<typename T>
	inline fake_stack<T>::fake_stack()
		:m_size(0),m_capacity(default_num)
	{
		data = static_cast<T*>(::operator new(default_num * sizeof(T)));
	}
	template<typename T>
	inline fake_stack<T>::fake_stack(const fake_stack& t)
		:m_capacity(t.m_capacity),m_size(t.m_size)
	{
		data = static_cast<T*>(::operator new(m_capacity * sizeof(T)));
	}

	template<typename T>
	inline fake_stack<T>::fake_stack(fake_stack&& t)
		:m_capacity(t.m_capacity), m_size(t.m_size),data(t.data)
	{
		t.data = nullptr;
	}

	template<typename T>
	inline void fake_stack<T>::push(const T& t)
	{
		if (m_size >= m_capacity) forward_reserve(m_capacity==0?5:m_capacity*2);
		new ((data + m_size)) T(t);
		m_size++;
	}

	template<typename T>
	inline void fake_stack<T>::push(T&& t)
	{
		if (m_size >= m_capacity) forward_reserve(m_capacity == 0 ? 5 : m_capacity * 2);
		new ((data + m_size)) T(std::move(t));
		m_size++;
	}

	template<typename T>
	inline void fake_stack<T>::forward_reserve(size_t m_capacity)
	{
		if (m_capacity < this->m_capacity) throw std::invalid_argument("容量小于当前大小");
		T* buffer = data;
		this->m_capacity = m_capacity;
		
		try
		{
			data = static_cast<T*>(::operator new(sizeof(T) * m_capacity));
		}
		catch (const std::exception&)
		{
			throw std::exception("内存不足");
		}
		size_t i = 0;	
			for (i; i < m_size; i++)
			{
				new (data + i) T(std::move(*(buffer + i)));
			}		
		operator delete (buffer);

	}

	template<typename T>
	inline T&& fake_stack<T>::pop()
	{
		return std::move(*(data + (--m_size)));
	}

	template<typename T>
	inline T fake_stack<T>::peek() const
	{
		return *(data+m_size-1);
	}

	template<typename T>
	inline bool fake_stack<T>::is_empty() const
	{
		return m_size==0;
	}

	template<typename T>
	inline size_t fake_stack<T>::size()
	{
		return m_size;
	}
	
}


