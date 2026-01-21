#pragma once
#include<memory>
#include<vector>
#include<algorithm>
namespace graph {
	//声明
	template<typename T>
	class Eagle;


	//点：记录与其相连的边：不管边的生命周期
	template<typename T>
	class Vertex
	{
	public:
		T value;
		using Eptr = std::shared_ptr<Eagle<T>>;
		using Eweakptr = std::weak_ptr<Eagle<T>>;
		Vertex() = default;
		Vertex(const T& value) 
			:value(value){}
	private:
		std::vector<Eweakptr> eagles;
		bool isEHeap = false;
	public:
		void push(Eptr ptr);
		void push(std::vector<Eptr> ptr);
		void fastPush(std::vector<Eptr> ptr);
		void fastPush(Eptr ptr) { eagles.push_back(ptr); }
		void fastHeapPush(Eptr ptr);
		void pop(Eptr ptr);
		void turnHeapE() {
			std::sort_heap(eagles.begin(), eagles.end()
				, [](Eweakptr a, Eweakptr b) {
					return (*(a.lock())) < (*(b.lock()));
				});
		}
		std::vector<Eweakptr>& getEagles() { return eagles; }
		const std::vector<Eweakptr>& getEagles() const { return eagles; }
	};

	//边:记录组成它的点：不管点的生命周期
	template<typename T>
	class Eagle
	{
	public:
		using Vptr = std::shared_ptr<Vertex<T>>;
		using Vweakptr = std::weak_ptr<Vertex<T>>;
		Eagle(const Vptr& vertex_0, const Vptr& vertex_1,int w=0)
			: vertex_0(vertex_0), vertex_1(vertex_1),weight(w)
		{
			if (vertex_0 == vertex_1) throw std::runtime_error("不可在一个点上建立边");
		}
	private:
		int weight;
		Vweakptr vertex_0;
		Vweakptr vertex_1;
	public:
		Vweakptr getVertex_0() { return vertex_0; }
		Vweakptr getVertex_1() { return vertex_1; }
		bool operator<(const Eagle& e) { return this->weight < e.weight;}
		bool operator==(const Eagle& e) {
			return vertex_0.lock() == e.vertex_0.lock() 
				&& vertex_1.lock() == e.vertex_1.lock();
		}

	};

	//图：管理所有边和点的生命周期
	template<typename T>
	class Graph
	{
	public:
		using Eptr = std::shared_ptr<Eagle<T>>;
		using Vptr = std::shared_ptr<Vertex<T>>;
		using Eweakptr = std::weak_ptr<Eagle<T>>;
		using Vweakptr = std::weak_ptr<Vertex<T>>;

		Graph() = default;
	private:
		std::vector<Eptr> eagles;
		std::vector<Vptr> vertexes;
		bool isEHeap=false;
	public:
		std::vector<Eptr>& getEagle() { return eagles; }
		const std::vector<Eptr>& getEagle() const { return eagles;}

		std::vector<Vptr>& getVertexes() { return vertexes; }
		const std::vector<Vptr>& getVertexes() const { return vertexes;}

		bool isHeap() const { return isHeap; };
		void turnHeap();
		void addV(Vptr ptr);
		void addV(const T& value,std::vector<Vptr> sides);
		void addV(const T& value);
		void fastAddV(Vptr ptr);
		void fastAddV(const T& value,std::vector<Vptr> sides);

		void AddE(Eptr a);
		void addE(Vptr a,Vptr b, int i=0);
		void fastAddE(Vptr a,Vptr b,int i = 0);
		void heapAddE(Vptr a,Vptr b,int i);
		void fastHeapAddE(Vptr a,Vptr b, int i);

		void deleteV(Vptr v);
		void deleteE(Eptr e);
		void heapDeleteE(Eptr e);

	};

	template<typename T>
	inline void Vertex<T>::push(Eptr ptr)
	{
		Vertex* a= ptr->getVertex_0().lock().get();
		Vertex* b= ptr->getVertex_1().lock().get();
		if (a != this && b != this) {
			throw std::runtime_error("此边不属于这个点");
		}
		for (auto& i : this->eagles)
		{
			if (*(i.lock()) == *ptr) {
				break;
			}
		}
		this->eagles.push_back(ptr);
		this->isEHeap = false;
	}

	template<typename T>
	inline void Vertex<T>::push(std::vector<Eptr> ptr)
	{
		bool isRight=true;
		for (auto& n : ptr)
		{
			for (auto& m : this->eagles)
			{
				if (*(m.lock()) == *n) {
					isRight = false;
					break;
				}
			}
			if (isRight) {
				this->eagles.push_back(n);
			}
			isRight = true;
		}
		isEHeap = false;
	}

	template<typename T>
	inline void Vertex<T>::fastPush(std::vector<Eptr> ptr)
	{
		for (auto& i : ptr)
		{
			this->eagles.push_back(i);
		}
		isEHeap = false;
	}

	template<typename T>
	inline void Vertex<T>::fastHeapPush(Eptr ptr)
	{
		this->eagles.push_back(ptr);
		std::push_heap(eagles.begin(), eagles.end()
			, [](Eweakptr a, Eweakptr b) {
				return (*(b.lock())) < (*(a.lock()));
			});
		isEHeap = true;
	}

	template<typename T>
	inline void Vertex<T>::pop(Eptr ptr)
	{
		for (typename std::vector<Eweakptr>::iterator i=this->eagles.begin()
			;i!=this->eagles.end();++i)
		{
			if ((*i).lock() == ptr) {
				this->eagles.erase(i);
				isEHeap = false;
				break;
			}
		}
	}

	template<typename T>
	inline void Graph<T>::fastAddV(const T& value, std::vector<Vptr> sides)
	{
		Vptr buf = std::make_shared<Vertex<T>>(value);
		this->vertexes.push_back(buf);
		for (auto& i : sides)
		{
			this->fastAddE(buf, i);
		}	
	}

	template<typename T>
	inline void Graph<T>::addV(const T& value, std::vector<Vptr> sides)
	{
		Vptr buf = std::make_shared<Vertex<T>>(value);
		this->vertexes.push_back(buf);
		for (auto& n : sides)
		{
			for (auto& m : this->vertexes)
			{
				if (n == m) {		
					this->addE(buf,m);
				}
			}
		}
	}

	template<typename T>
	inline void Graph<T>::addV(const T& value)
	{
		this->vertexes.push_back(std::make_shared<Vertex<T>>(value));
	}

	template<typename T>
	inline void Graph<T>::fastAddV(Vptr ptr)
	{
		this->vertexes.push_back(ptr);
	}

	template<typename T>
	inline void Graph<T>::turnHeap()
	{
		if (isEHeap) return;
		std::sort_heap(eagles.begin(), eagles.end()
			, [](Eptr a, Eptr b) {
				return (*(b)) < (*(a));
			});
		isEHeap = true;
	}

	template<typename T>
	inline void Graph<T>::addV(Vptr ptr)
	{
		for (auto& i : this->vertexes)
		{
			if (i == ptr) {
				return;
			}
		}
		this->vertexes.push_back(ptr);

		for (auto& n : ptr->getEagles())
		{
			if (n.lock() != nullptr) {
				this->AddE(n.lock());
			}
		}
	}

	template<typename T>
	inline void Graph<T>::fastAddE(Vptr a, Vptr b,int i)
	{
		Eptr e = std::make_shared<Eagle<T>>(a, b,i);
		a->fastPush(e);
		b->fastPush(e);
		this->eagles.push_back(e);
		isEHeap = false;
	}

	template<typename T>
	inline void Graph<T>::AddE(Eptr a)
	{
		a->getVertex_0().lock()->push(a);
		a->getVertex_1().lock()->push(a);
		for (auto& i : this->eagles)
		{
			if ((*i) == *a) {
				return;
			}
		}
		this->eagles.push_back(a);
	}

	template<typename T>
	inline void Graph<T>::addE(Vptr a, Vptr b,int i)
	{
		bool is = true;
		for (auto& i : this->vertexes)
		{
			if (a == i) {
				is = false;
				break;
			}
		}
		if (is) { throw std::runtime_error("提供的点不存在");}
		is = true;
		for (auto& i : this->vertexes)
		{
			if (b == i) {
				is = false;
				break;
			}
		}
		if (is) { throw std::runtime_error("提供的点不存在"); }

		Eptr e = std::make_shared<Eagle<T>>(a, b,i);
		a->push(e);
		b->push(e);
		this->eagles.push_back(e);
		isEHeap = false;
	}

	template<typename T>
	inline void Graph<T>::fastHeapAddE(Vptr a, Vptr b, int i)
	{
		fastAddE(a, b,i);
		std::push_heap(eagles.begin(), eagles.end()
			, [](Eptr a, Eptr b) {
				return (*(b)) < (*(a));
			});
		isEHeap = true;
	}

	template<typename T>
	inline void Graph<T>::deleteV(Vptr v)
	{
		for (auto& i : v->getEagles())
		{
			if (i.lock() != nullptr) {
				deleteE(i.lock());
			}
		}
		for (typename std::vector<Vptr>::iterator i = vertexes.begin()
			; i !=vertexes.end(); ++i)
		{
			if ((*i) == v) {
				std::iter_swap(i,vertexes.end()-1);
				vertexes.pop_back();
				isEHeap = false;
			}
		}
	}

	template<typename T>
	inline void Graph<T>::deleteE(Eptr e)
	{

	}

	template<typename T>
	inline void Graph<T>::heapAddE(Vptr a, Vptr b, int i)
	{
		addE(a, b,i);
		std::push_heap(eagles.begin(), eagles.end()
			, [](Eptr a, Eptr b) {
				return (*(b)) < (*(a));
			});
		isEHeap = true;
	}

}
