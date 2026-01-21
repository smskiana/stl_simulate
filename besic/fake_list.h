#pragma once
#include<initializer_list>
#include<stdexcept>
namespace fake {
	template<typename T>
	struct ListNode
	{	
	public:
		T* value;
		ListNode* next;
		ListNode* forward;
		ListNode() {
			value = nullptr;
			this->forward = this;
			this->next = this;
		}
		ListNode(const T& t) {
			this->value = new T(t);
			next = nullptr;
			forward = nullptr;
		}
		ListNode(T&& t) {
			this->value = new T(std::move(t));
			next = nullptr;
			forward = nullptr;
		}
	};
		
	template<typename T>
	class fake_list
	{
	private:			
		ListNode<T>* guardNode;
	protected:
		size_t m_size;
	public:

		//内部类
		class iterator
		{
		public:
			iterator(ListNode<T>* pPos,const fake_list& boss);
			~iterator();
			iterator& operator=(ListNode<T>* pPos);
			iterator operator++(int i);
			iterator& operator++();
			iterator operator--(int i);
			iterator& operator--();
			T& operator *();
			const T& operator *() const;
			bool operator!=(const iterator& other) const { return pPos != other.pPos; };
			bool operator==(const iterator& other) const { return pPos == other.pPos; };
			operator ListNode<T>* () { return this->pPos; };
		private:
			ListNode<T>* guardnode;
			ListNode<T>* pPos;
		};

		//禁止拷贝构造
		fake_list(const fake_list&) = delete;
		fake_list& operator=(const fake_list&) = delete;

		fake_list<T>& operator=(fake_list&& pList);
		fake_list();
		fake_list(fake_list&&);
		fake_list(size_t num, T& value);
		fake_list(std::initializer_list<T> init);
		~fake_list();

		void push_back(const T & value);
		void push_back(T&& aft);
		void push_front(const T& value);
		void push_front(T&& aft);
		T&& pop_back();
		size_t size() const;
		iterator insert(ListNode<T>* pPos,T& value);
		void erase(ListNode<T>* pPos);
		iterator Begin()const;
		iterator End() const;
		void release();
		void swap(fake_list<T>& member);
	};




	template<typename T>
	inline fake_list<T>& fake_list<T>::operator=(fake_list&& pList) 
	{
		this->guardNode = pList.guardNode;
		return *this;
	}
	template<typename T>
	inline fake_list<T>::fake_list()
		:guardNode(new ListNode<T>()),m_size(0)
	{
	}
	template<typename T>
	inline fake_list<T>::fake_list(fake_list&& pList)
		:guardNode(pList.guardNode),m_size(pList.m_size)
	{
		pList.guardNode = nullptr;
	}
	template<typename T>
	inline fake_list<T>::fake_list(size_t num, T& value)
		:guardNode(new ListNode<T>()), m_size(0)
	{
		for (size_t i = 0; i < num; i++)
		{
			push_back(value);
		}
		
	}
	template<typename T>
	inline fake_list<T>::fake_list(std::initializer_list<T> init)
		:guardNode(new ListNode<T>()),m_size(0)
	{
		for (T t : init) {
			push_back(t);
		}
	}
	template<typename T>
	inline fake_list<T>::~fake_list()
	{
		ListNode<T>* current = guardNode->next;
		while (current != guardNode) {
			ListNode<T>* next = current->next;
			delete current;
			current = next;
		}
		m_size = 0;
		delete guardNode;
	}
	template<typename T>
	inline void fake_list<T>::push_back(const T& value)
	{
		ListNode<T>* newNode = new ListNode<T>(value);
		newNode->forward = guardNode->forward;
		newNode->next = guardNode;
		guardNode->forward->next = newNode;
		guardNode->forward = newNode;
		m_size++;
	}
	template<typename T>
	inline void fake_list<T>::push_back(T&& aft)
	{
		ListNode<T>* newNode = new ListNode<T>(std::move(aft));
		newNode->forward = guardNode->forward;
		newNode->next = guardNode;
		guardNode->forward->next = newNode;
		guardNode->forward = newNode;
		m_size++;
	}
	template<typename T>
	inline void fake_list<T>::push_front(const T& value)
	{
		ListNode<T>* newNode = new ListNode<T>(value);
		guardNode->next->forward = newNode;
		newNode->next = guardNode->next;
		newNode->forward = guardNode;
		guardNode->next = newNode;
		m_size++;
	}
	template<typename T>
	inline void fake_list<T>::push_front(T&& aft)
	{
		ListNode<T>* newNode = new ListNode<T>(std::move(aft));
		guardNode->next->forward = newNode;
		newNode->next = guardNode->next;
		newNode->forward = guardNode;
		guardNode->next = newNode;
		m_size++;
	}
	template<typename T>
	inline T&& fake_list<T>::pop_back()
	{
		if (guardNode->next == guardNode) throw std::exception("不可访问!");
		ListNode<T>* buffer = guardNode->forward;
		T* t = guardNode->forward->value;
		buffer->value = nullptr;
		guardNode->forward = buffer->forward;
		guardNode->forward->next = guardNode;
		delete buffer;
		m_size--;
		return std::move(*t);
	}
	template<typename T>
	inline size_t fake_list<T>::size() const
	{
		return m_size;
	}
	template<typename T>
	inline typename fake_list<T>::iterator fake_list<T>::insert(ListNode<T>* pPos, T& value)
	{
		ListNode<T>* newOne = new ListNode<T>(value);
		
		newOne->next = pPos->next;
		newOne->forward = pPos;
		pPos->next->forward = newOne;
		pPos->next = newOne;

	}
	template<typename T>
	inline void fake_list<T>::erase(ListNode<T>* pPos)
	{
		if(pPos==guardNode) throw std::invalid_argument("未定义行为");
		pPos->forward->next = pPos->next;
		pPos->next->forward = pPos->forward;
		delete pPos;
		m_size--;

	}
	template<typename T>
	inline typename fake_list<T>::iterator fake_list<T>::Begin() const
	{
		return iterator(guardNode->next,*this);
	}
	template<typename T>
	inline typename fake_list<T>::iterator fake_list<T>::End() const
	{
		return iterator(guardNode,*this);
	}
	template<typename T>
	inline void fake_list<T>::release()
	{
		ListNode<T>* current = guardNode->next;
		while (current != guardNode) {
			ListNode<T>* next = current->next;
			delete current;
			current = next;
		}
		m_size = 0;
		guardNode->forward = guardNode;
		guardNode->next = guardNode;
	}
	template<typename T>
	inline void fake_list<T>::swap(fake_list<T>& member)
	{
		ListNode<T>* t= guardNode;

		m_size = member.m_size;
		this->guardNode = member.guardNode;
	}
	template<typename T>
	inline  fake_list<T>::iterator::iterator(ListNode<T>* pPos, const fake_list& boss)
		:pPos(pPos),
		guardnode(boss.guardNode)
	{

	}
	template<typename T>
	inline  fake_list<T>::iterator::~iterator()
	{
		this->guardnode = nullptr;
		this->pPos = nullptr;
	}
	template<typename T>
	inline typename fake_list<T>::iterator& fake_list<T>::iterator::operator=(ListNode<T>* pPos)
	{
		this->pPos = pPos;
		return *this;
	}
	template<typename T>
	inline typename fake_list<T>::iterator fake_list<T>::iterator::operator++(int i)
	{
		iterator temp = *this;
		pPos = pPos->next;
		return temp;
	}
	template<typename T>
	inline typename fake_list<T>::iterator& fake_list<T>::iterator::operator++()
	{
		pPos = pPos->next;
		return *this;
	}
	template<typename T>
	inline typename fake_list<T>::iterator fake_list<T>::iterator::operator--(int i)
	{
		iterator temp = *this;
		pPos = pPos->forward;
		return temp;
	}
	template<typename T>
	inline typename fake_list<T>::iterator& fake_list<T>::iterator::operator--()
	{
		this->pPos = this->pPos->forward;
		return  *this;
		
	}
	template<typename T>
	inline  T& fake_list<T>::iterator::operator*()
	{
		if (this->guardnode == this->pPos) 
			throw std::invalid_argument("未定义行为");
	
		return *(this->pPos->value);
	}
	template<typename T>
	inline  const T& fake_list<T>::iterator::operator *() const
	{
		if (this->guardnode == this->pPos)
			throw std::invalid_argument("未定义行为");

		return *(this->pPos->value);
	}
	
}

