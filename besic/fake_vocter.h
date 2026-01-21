#pragma once
#include<new>
#include<fstream>
#include <initializer_list>
#include<stdexcept>
namespace fake {
	template<typename VAL>
	class fake_vocter
	{		
	protected:
		VAL* data;
		size_t m_size;
		size_t m_capacity;
	public:
		typedef VAL* iterator;
	
		fake_vocter();
		fake_vocter(const fake_vocter& vector);
		fake_vocter(fake_vocter&& vector) noexcept;
		fake_vocter(std::initializer_list<VAL> init);
		fake_vocter(size_t num,VAL aft=VAL());
		fake_vocter(const VAL * begin, const VAL * End);	
		~fake_vocter();
		virtual size_t size() const;
		size_t capacity()const;
		VAL* begin()const;
		VAL* End() const;
		void erase(iterator pPos);
		void insert(VAL* position,VAL value);
		void ReServe(size_t num);
		void push_back(const VAL& value);
		void push_back(VAL&& value);
		VAL&& pop_back();
		void release();
		void write_tofile(const char* name) const;
		fake_vocter<VAL>& operator=(fake_vocter<VAL>&&);
		fake_vocter& operator=(const fake_vocter&);
		VAL& operator[](size_t i);
		const VAL& operator[](size_t i) const;
	};

	template<typename VAL>
	inline fake_vocter<VAL>& fake_vocter<VAL>::operator=(const fake_vocter<VAL>& member)
	{
		if (this != &member) {
			release();
			// 2. 复制新数据
			m_size = member.m_size;
			m_capacity = member.m_capacity;
			data = static_cast<VAL*>(::operator new(m_capacity * sizeof(VAL)));
			size_t i = 0;
			try {
				for (i = 0; i < m_size; i++) {
					new (&data[i]) VAL(member.data[i]);
				}
			}
			catch (...) {
				for (size_t j = 0; j < i; ++j) data[j].~VAL();
				::operator delete(data);
				throw;
			}
		}
		return *this;
	}


	template<typename VAL>
	inline fake_vocter<VAL>::fake_vocter(fake_vocter&& vector) noexcept
		:data(vector.data),m_size(vector.m_size),m_capacity(vector.m_capacity)
	{
		vector.data = nullptr;
	}

	template<typename VAL>
	inline fake_vocter<VAL>::fake_vocter(std::initializer_list<VAL> init_list)
		:m_capacity(init_list.size()), m_size(init_list.size())
	{
		data = static_cast<VAL*>(::operator new(m_capacity * sizeof(VAL)));
		size_t i = 0;
		try {
			for (const VAL* it = init_list.begin(); it != init_list.end(); ++it, ++i) {
				new (&data[i]) VAL(*it); // 调用 T 的拷贝构造函数
			}
		}
		catch (...) {
			// 异常时析构已构造的对象并释放内存
			for (size_t j = 0; j < i; ++j) {
				data[j].~VAL();
			}
			::operator delete(data);
			throw;
		}
	}

	template<typename VAL>
	inline fake_vocter<VAL>::fake_vocter()
	{
		m_size = 0;
		m_capacity = 5;
		size_t i=0;
		try
		{
			data = static_cast<VAL*>(::operator new(m_capacity * sizeof(VAL)));
			for (i = 0; i < m_size; i++) {
				new (&data[i]) VAL();
			}
		}
		catch (...)
		{
			for (size_t j = 0; j < i; ++j) {
				data[j].~VAL();
			}
			::operator delete(data);
			throw;
		}

	}

	template<typename VAL>
	inline fake::fake_vocter<VAL>::fake_vocter(size_t num, VAL aft)
		:m_size(num), m_capacity(num)
	{
		size_t i=0;
		try
		{
			data = static_cast<VAL*>(::operator new(m_capacity * sizeof(VAL)));
			for (i = 0; i < m_size; i++) {
				new (&data[i]) VAL(aft);
			}
		}
		catch (...)
		{
			for (size_t j = 0; j < i; ++j) {
				data[j].~VAL();
			}
			::operator delete(data);
			throw;
		}


	}

	template<typename VAL>
	inline fake_vocter<VAL>::fake_vocter(const VAL* begin, const VAL* End)
		:data(nullptr)
	{
		
		m_capacity = End - begin;
		m_size = m_capacity;
		size_t i=0;
		try
		{
			data = static_cast<VAL*>(::operator new(m_capacity * sizeof(VAL)));
			for (begin; begin!=End; begin++,i++) {
				new (&data[i]) VAL(*begin);
			}
		}
		catch (...)
		{
			for (size_t j = 0; j < i; ++j) {
				data[j].~VAL();
			}
			::operator delete(data);
			throw std::runtime_error("内存不足");
		}
	}

	template<typename VAL>
	inline fake_vocter<VAL>::fake_vocter(const fake_vocter& vector)
		:m_size(vector.m_size), m_capacity(vector.m_capacity)
	{
		size_t i=0;
		try
		{
			data = static_cast<VAL*>(::operator new (m_capacity * sizeof(VAL)));
			for (i = 0; i < m_size; i++) {
				new (&data[i]) VAL(vector.data[i]);
			}
		}
		catch (...)
		{
			for (size_t j = 0; j < i; ++j) {
				data[j].~VAL();
			}
			::operator delete(data);
			throw;
		}
	}

	template<typename VAL>
	inline fake_vocter<VAL>::~fake_vocter()
	{
		release();
	}

	template<typename VAL>
	inline  size_t fake_vocter<VAL>::size() const
	{
		return m_size;
	}

	template<typename VAL>
	inline size_t fake_vocter<VAL>::capacity() const
	{
		return m_capacity;
	}

	template<typename VAL>
	inline VAL* fake::fake_vocter<VAL>::begin()const
	{
		return data;
	}

	template<typename VAL>
	inline VAL* fake::fake_vocter<VAL>::End()const
	{
		return data + m_size;
	}

	template<typename VAL>
	inline void fake_vocter<VAL>::erase(iterator pPos)
	{
		for (iterator it = pPos; it != End() - 1; ++it) {
			it->~VAL();                  // 析构当前元素
			new (it) VAL(std::move(*(it + 1))); // 移动构造
		}
		m_size--;
	}

	template<typename VAL>
	inline void fake::fake_vocter<VAL>::insert(VAL* position, VAL value)
	{
		for (VAL* s = position; s != End(); s++) {
			VAL buffer = *s;
			*s = value;
			value = buffer;
		}
		push_back(value);
	}

	template<typename VAL>
	inline void fake_vocter<VAL>::ReServe(size_t num)
	{
		if (num < m_size) throw std::invalid_argument("容量小于当前大小");//排除个例
		VAL* buffer = data;
		size_t i = 0;
		try
		{
			data = static_cast<VAL*>(::operator new(num * sizeof(VAL)));
			for (i = 0; i < m_size; i++) {
				new (&data[i]) VAL(buffer[i]);
			}
		}
		catch (...)
		{
			for (size_t j = 0; j < i; ++j) {
				data[j].~VAL();
			}
			::operator delete(data);
			throw;
		}

		// 1. 析构所有已构造的对象
		for (size_t i = 0; i < m_size; ++i) {
			buffer[i].~VAL();
		}
		// 2. 释放内存
		::operator delete(buffer);
		this->m_capacity = num;
		return;
	}

	template<typename VAL>
	inline void fake_vocter<VAL>::push_back(const VAL& value)
	{
		if (m_size + 1 > m_capacity) {
			ReServe(m_capacity == 0 ? 1 : 2 * m_capacity);
		}
		new (&data[m_size]) VAL(value); //  使用 placement new 构造
		m_size++;
	}

	template<typename VAL>
	inline void fake_vocter<VAL>::push_back(VAL&& value)
	{
		if (m_size + 1 > m_capacity) {
			ReServe(m_capacity == 0 ? 1 : 2 * m_capacity);
		}
		new (&data[m_size]) VAL(std::move(value)); //  使用 placement new 构造
		m_size++;
	}

	template<typename VAL>
	inline VAL&& fake_vocter<VAL>::pop_back()
	{
		m_size--;
		return std::move(*(data+m_size));
	}

	template<typename VAL>
	inline void fake_vocter<VAL>::release()
	{
		// 1. 释放当前资源
		for (size_t i = 0; i < m_size; ++i) {
			data[i].~VAL();
		}
		::operator delete(data);
		data = nullptr;
		m_size = 0;
		m_capacity = 0;
	}

	template<typename VAL>
	inline void fake_vocter<VAL>::write_tofile(const char* name) const
	{
		std::ofstream file(name,std::ios::app);
		for (size_t i = 0; i < m_size; i++)
		{		
			file << data[i];
		}
		file << std::endl;
		file.close();
	}

	template<typename VAL>
	inline VAL& fake::fake_vocter<VAL>::operator[](size_t i)
	{
		if (i >=m_size) throw std::invalid_argument("无法访问不存在的东西");
		return data[i];
	}

	template<typename VAL>
	inline fake_vocter<VAL>& fake_vocter<VAL>::operator=(fake_vocter<VAL>&& member)
	{
		if (this != &member) {			
			release();
			// 2. 转移资源
			data = member.data;
			m_size = member.m_size;
			m_capacity = member.m_capacity;

			// 3. 置空 other
			member.data = nullptr;
			member.m_size = 0;
			member.m_capacity = 0;
		}
		return *this;
	}

	template<typename VAL>
	inline const VAL& fake_vocter<VAL>::operator[](size_t i) const
	{
		if (i >= m_size) throw std::invalid_argument("无法访问不存在的东西");
		return data[i];
	}
	
}

