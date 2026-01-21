#pragma once
#include<new>
#include <stdexcept>
namespace fake {
	template<typename T>
	class fake_deque
	{
	private:	
		size_t map_capacity;
		const static  unsigned int default_array_size = 5;
		const static unsigned int default_map_size = 2;
		const size_t single_size = default_array_size * sizeof(T);
		size_t map_size;
		size_t start;
		size_t start_size;
		size_t end;
		size_t end_size;
		T** source;
		size_t m_size;
		void forward_reserve(size_t size);
		void back_reserve(size_t size);
		void back_shrunk(size_t size);
		void set_content(const fake::fake_deque<T>& member);
	public:

		class iterator{
		private:
			T** Node;
			T* begin;
			T* end;
			T* current;
		public:
			iterator(const fake_deque<T>* de);
			iterator(const fake_deque<T>* de, T* t,T** Node);
			iterator& operator++(int);
			iterator& operator++();
			iterator& operator--();
			iterator& operator--(int);

			const T& operator*() const;
			T& operator*();
			bool operator==(iterator n) const;
			bool operator==(T* t)  const;
			bool operator!=(iterator n) const;
			operator T* ();
		};

		fake_deque();
		fake_deque(const fake_deque& member);	
		fake_deque(fake_deque&& member);
		~fake_deque();

		void push_back(const T& t);
		void push_back(T&& t);
		void push_front(const T& t);
		void push_front(T&& t);
		T&& pop_back();
		T&& pop_front(); 
		const T& peek_front() const;
		const T& peek_back() const; 
		void fit();
		void release();
		void swap(fake_deque<T>& member);
		iterator front_end() const;
		iterator front_begin() const;
		iterator back_end() const;
		iterator back_begin() const;
		size_t size() const;

		const T& operator[](size_t t) const ;
		fake_deque& operator=(fake_deque<T>&& member);
		fake_deque& operator=(const fake_deque<T>& member);
		T& operator[](size_t t) ;

	};

	template<typename T>
	inline void fake_deque<T>::forward_reserve(size_t size)
	{
		map_capacity+=size;
		end += size;
		T** buffer=nullptr;
		try
		{
			buffer = static_cast<T**>(::operator new(map_capacity * sizeof(T*)));
		}
		catch (const std::exception&)
		{
			map_capacity -= size;
			throw std::runtime_error("内存不足");
			
		}		
		for (size_t n = size; n < map_capacity; n++)
		{
			*(buffer + n) = *(source+n-size);
		}		
		operator delete(source);
		source = buffer;
	}

	template<typename T>
	inline void fake_deque<T>::back_reserve(size_t size)
	{
		map_capacity+=size;
		T** buffer=nullptr;
		try
		{	
			buffer = static_cast<T**>(::operator new(map_capacity * sizeof(T*)));
		}
		catch (const std::exception&)
		{
			operator delete(buffer);
			map_capacity -= size;
			throw std::runtime_error("内存不足");
		}
		for (size_t n = 0; n < map_capacity -size; n++)
		{
			*(buffer + n) =*(source + n);
		}
		operator delete(source);
		source = buffer;
	}

	template<typename T>
	inline void fake_deque<T>::back_shrunk(size_t size)
	{
	}

	template<typename T>
	inline fake_deque<T>::fake_deque()
		:map_size(0),
		start_size(0),
		end_size(0),
		map_capacity(0),
		source(nullptr),
		start(0),
		end(0),
		m_size(0)
	{
		
	}

	template<typename T>
	inline fake_deque<T>::fake_deque(const fake_deque& member)
		:map_size(member.map_size),
		map_capacity(member.map_capacity),
		start(member.start),
		end(member.end),
		start_size(member.start_size),
		end_size(member.end_size),
		m_size(member.m_size)
	{
		set_content(member);

	}
	template<typename T>
	inline void fake_deque<T>::set_content(const fake::fake_deque<T>& member)
	{
		try
		{
			source = static_cast<T**>(::operator new(map_capacity * sizeof(T*)));
			size_t i = 0;
			try
			{
				for (i = start; i <= end; i++)
				{
					source[i] = static_cast<T*>(::operator new(map_capacity * sizeof(T)));
				}
				size_t n = 0;
				try
				{
					for (n = 0; n < m_size; n++) {
						new(&(this->operator[](n))) T(member[n]);
					}
				}
				catch (const std::exception&)
				{
					for (size_t t = 0; t < n; t++) {
						this->operator[](n).~T();
					}
					throw std::runtime_error("内存不足");
				}
			}
			catch (const std::exception&)
			{
				for (size_t m = start; m < i; m++)
				{
					operator delete(&source[m]);
				}
				throw std::runtime_error("内存不足");
			}

		}
		catch (const std::exception&)
		{
			operator delete(source);
			map_size = 0;
			map_capacity = 0;
			start = 0;
			end = 0;
			start_size = 0;
			end_size = 0;
			throw std::runtime_error("内存不足");

		}

	}

	template<typename T>
	inline fake_deque<T>::fake_deque(fake_deque&& member)
		:map_size(member.map_size),
		map_capacity(member.map_capacity),
		start(member.start),
		end(member.end),
		start_size(member.start_size),
		end_size(member.end_size),
		source(member.source),
		m_size(member.m_size)
	{
		member.source = nullptr;
	}

	template<typename T>
	inline fake_deque<T>::~fake_deque()
	{
		release();
	}

	template<typename T>
	inline void fake_deque<T>::push_back(const T& t)
	{	
		if (end_size==0||end_size >= default_array_size) {
			if (end_size == 0 || map_size == map_capacity) back_reserve(map_size/2==0?1:map_size/2);
			map_size++;
			T* buffer = nullptr;
			try
			{
				buffer = static_cast<T*>(::operator new(single_size));
			}
			catch (const std::exception&)
			{
				throw std::runtime_error("内存不足");
			}		
			*(map_size + source - 1) = buffer;
			end = map_size - 1;
			end_size = 0;
		}
		new (source[end] + end_size) T(t);
		m_size++;
		end_size++;
	}

	template<typename T>
	inline void fake_deque<T>::push_back(T&& t)
	{
		if (end_size==0||end_size >= default_array_size) {
			if (end_size == 0 ||map_size == map_capacity) back_reserve(map_size/2==0?1:map_size/2);
			map_size++;
			T* buffer = nullptr;
			try
			{
				buffer = static_cast<T*>(::operator new(single_size));
			}
			catch (const std::exception&)
			{
				throw std::runtime_error("内存不足");
			}
			*(map_size + source - 1) = buffer;
			end=map_size-1;
			end_size = 0;
		}
		new (source[end] + end_size) T(std::move(t));
		m_size++;
		end_size++;
	}

	template<typename T>
	inline void fake_deque<T>::push_front(const T& t)
	{
		if (start_size == 0 || start_size >= default_array_size) {
			if (start_size == 0 || map_size == map_capacity) forward_reserve(map_size / 2 == 0 ? 1 : map_size / 2);
			map_size++;
			T* buffer = nullptr;
			try
			{
				buffer = static_cast<T*>(::operator new(single_size));
			}
			catch (const std::exception&)
			{
				throw std::runtime_error("内存不足");
			}
			*(source - map_capacity + map_size) = buffer;
			start = map_capacity - map_size;
			start_size = 0;
		}
		start_size++;
		m_size++;
		new (source[start] +default_array_size-start_size) T(t);		
	}

	template<typename T>
	inline void fake_deque<T>::push_front(T&& t)
	{
		if (start_size==0||start_size >= default_array_size) {
			if (start_size == 0 ||map_size == map_capacity) forward_reserve(map_size / 2 == 0 ? 1 : map_size / 2);
			map_size++;
			T* buffer = nullptr;
			try
			{
				buffer = static_cast<T*>(::operator new(single_size));
			}
			catch (const std::exception&)
			{
				throw std::runtime_error("内存不足");
			}
			*(source + map_capacity - map_size) = buffer;
			start = map_capacity - map_size;
			start_size = 0;
		}
		start_size++;
		m_size++;
		new (source[start] +default_array_size-start_size) T(std::move(t));		
	}

	template<typename T>
	inline T&& fake_deque<T>::pop_back()
	{			
		if (end_size == 0) {
			end_size = 5;
			end--;
		}
		if ((source[end]+end_size-1) == front_end()) throw std::runtime_error("队列已空");
		T t = std::move(*(source[end]+end_size-1));	
		end_size--;
		if (end_size == 0) {
			map_size--;
			operator delete(source[end]);
			source[end] = *(source + map_size - 1);
			end_size = default_array_size;
		}
		//(map[end] + end_size - 1)->~T();
		m_size--;
		return std::move(t);
	}

	template<typename T>
	inline T&& fake_deque<T>::pop_front()
	{
		if (start_size == 0) {
			start_size = default_array_size;
		}
		if ((source[start] + default_array_size - start_size) == back_end()) throw std::runtime_error("队列已空");
		T t = std::move(*(source[start] + default_array_size - start_size));
		start_size--;
		if (start_size == 0) {
			map_size--;
			operator delete(source[start]);
			start = map_capacity - map_size;
			start_size = default_array_size;
		}
		m_size--;
		return std::move(t);
	}

	template<typename T>
	inline const T& fake_deque<T>::peek_front() const
	{
		return start_size == 0? *(source[start]): *(source[start] + default_array_size - start_size);
	}

	template<typename T>
	inline const T& fake_deque<T>::peek_back() const
	{
		return end_size == 0 ? *(source[end] + default_array_size - 1) : *(source[end] + end_size - 1);
	}

	template<typename T>
	inline void fake_deque<T>::fit()
	{
		T** buffer = nullptr;
	
		buffer = static_cast<T**>(::operator new(map_size*sizeof(T*)));
		
		size_t i=0;
		for (size_t n = start; n != end + 1; i++, n++)
		{
			*(buffer + i) = (source[n]);
		}
		operator delete (source);
		map_capacity = map_size;
		source = buffer;
		source[start] = *buffer;
		if(map_size>0)
		source[end] = *(buffer + map_size - 1);	
		else source[end] = source[start];
	}

	template<typename T>
	inline void fake_deque<T>::release()
	{
		if (source == nullptr) {
			return;
		}
		if (start_size) {
			for (size_t n = 0; n < start_size; n++)
			{
				(source[start] + this->default_array_size - n - 1)->~T();
			}
			operator delete(source[start]);
		}

		for (T** n = &source[start]+1; n<&source[end]; n++)
		{
			for (T* t = *n; t != (*n + default_array_size - 1);t++) {
				t->~T();
			}
			operator delete(*n);
		}
		if (end_size) {
			for (size_t n = 0; n < end_size; n++)
			{
				(source[end] + n)->~T();
			}
			operator delete(source[end]);
		}
		operator delete(source);
		source = nullptr;
		start = 0;
		end = 0;
		start_size = 0;
		end_size = 0;
		m_size = 0;
		map_size = 0;
		map_capacity = 0;
	}

	template<typename T>
	inline void fake_deque<T>::swap(fake_deque<T>& member)
	{
		T** buffer=source;
		size_t number_buffer=start;
		this->source = member.source;

		member.source = buffer;
		this->start = member.start;
		member.start = number_buffer;

		number_buffer = end;
		this->end = member.end;
		member.end = number_buffer;

		number_buffer = this->start_size;
		this->start_size = member.start_size;
		member.start_size = number_buffer;

		number_buffer = this->end_size;
		this->end_size = member.end_size;
		member.end_size = number_buffer;

		number_buffer = this->map_size;
		this->map_size = member.map_size;
		member.map_size = number_buffer;

		number_buffer = this->m_size;
		this->m_size = member.map_size;
		member.m_size = number_buffer;

	}

	template<typename T>
	inline typename fake_deque<T>::iterator fake_deque<T>::front_end() const
	{
		if (!start_size) {
			return iterator(this, *source - 1, source);
		}
		size_t n = default_array_size - start_size;
		if (n == 0) {
			return iterator(this, source[start-1] + default_array_size - 1,source+start-1);
		}
		return iterator(this,source[start] + n - 1,source + start);
	}

	template<typename T>
	inline typename fake_deque<T>::iterator fake_deque<T>::front_begin() const
	{
		if (start_size == 0) {
			return  iterator(this);
		}
		return iterator(this, source[start] + default_array_size - start_size,source+start);
	}

	template<typename T>
	inline typename fake_deque<T>::iterator fake_deque<T>::back_end() const
	{
		if (!end_size) {
			return iterator(this,(*source)+default_array_size , source);
		}
		if (end_size == default_array_size) {
			return  iterator(this, (*(source + end+1)), source + end + 1);
		}
		return iterator(this, *(source + end + 1), source + end);
	}

	template<typename T>
	inline typename fake_deque<T>::iterator fake_deque<T>::back_begin() const
	{	
		if (end_size == 0) {
			return  iterator(this, *(source + map_size - 1)+default_array_size-1, source + map_size - 1);
		}
		return  iterator(this, source[end] + end_size - 1,source+end);
	}

	template<typename T>
	inline size_t fake_deque<T>::size() const
	{
		return m_size;
	}

	template<typename T>
	inline const T& fake_deque<T>::operator[](size_t t) const
	{
		size_t root = t / default_array_size;
		size_t node = t % default_array_size;
		int n = start - node;
		if (n >= 0) {
			return source[start + root][node + default_array_size - start_size];
		}
		else
		{
			n = -n;
			return source[start + root + 1][n];
		}
	}

	template<typename T>
	inline fake_deque<T>& fake_deque<T>::operator=(fake_deque<T>&& member)
	{
		if (this == &member) return *this;
		release();
		this->source = member.source;
		this->start = member.start;
		this->end = member.end;
		this->start_size = member.start_size;
		this->end_size = member.end_size;
		this->map_size = member.map_size;
		this->m_size = member.map_size;
		return *this;
	}

	template<typename T>
	inline fake_deque<T>& fake_deque<T>::operator=(const fake_deque<T>& member)
	{
		if(this==&member) return *this;
		release();
		set_content(member);
		return *this;
	}

	template<typename T>
	inline T& fake_deque<T>::operator[](size_t t)
	{
		
		size_t root= t / default_array_size;
		size_t node = t % default_array_size;
		int n = start_size - node;
		if (n >= 0) {
			return source[start+root][node+default_array_size-start_size];
		}
		else
		{
			n = -n;
			return source[start+root+1][n];
		}
	}
	
	template<typename T>
	inline fake_deque<T>::iterator::iterator(const fake_deque<T>* de)
		:Node(de->source),
		begin(*(de->source)),
		end(*(de->source)+default_array_size),
		current(*(de->source))
	{

	}

	template<typename T>
	inline fake_deque<T>::iterator::iterator(const fake_deque<T>* de, T* t, T** Node)
		:Node(Node),
		begin(*(Node)),
		end(*(Node) + default_array_size),
		current(t)
	{

	}

	template<typename T>
	inline typename fake_deque<T>::iterator& fake_deque<T>::iterator::operator++(int)
	{
		current++;
		if (current = this->end) {
			Node++;
			current = *(Node);
			begin = *(Node);
			end = *(Node+default_array_size-1);
		}
		return *this;
	}

	template<typename T>
	inline const T& fake::fake_deque<T>::iterator::operator*() const 
	{
		return *current;
	}

	template<typename T>
	inline T& fake_deque<T>::iterator::operator*() 
	{
		return *current;
	}

	template<typename T>
	inline bool fake_deque<T>::iterator::operator==(iterator n) const
	{
		return current==n.current;
	}

	template<typename T>
	inline bool fake_deque<T>::iterator::operator==(T* t) const
	{
		return current == t;
	}

	template<typename T>
	inline bool fake_deque<T>::iterator::operator!=(iterator n) const 
	{
		return current!=n.current;
	}
	template<typename T>
	inline fake_deque<T>::iterator::operator T* ()
	{
		return current;
	}

	template<typename T>
	void swap(fake_deque<T> a, fake_deque<T> b) {
		a.swap(b);
	}
	
}

