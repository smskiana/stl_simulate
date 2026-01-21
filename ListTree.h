#pragma once
#include<memory>
#include<vector>
#include<queue>
#include <stdexcept>
namespace Tree {
	template<typename T>
	class ListTree
	{
	public:
		struct Node;
		using NodePos = std::shared_ptr<Node>;
		struct Node
		{
			std::unique_ptr<T> value;
			std::shared_ptr<std::vector<NodePos>> children;
			typename std::vector<NodePos>::iterator position;
			std::weak_ptr<Node> parent;
			virtual void place() {};
			Node(const T& value
				, const std::shared_ptr<std::vector<NodePos>>& children = nullptr
				, const std::shared_ptr<Node>& parent = nullptr)
				: value(std::make_unique<T>(value)), children(children), parent(parent)
			{
			}
			Node() = default;
		};
		class DeepFirstIterator
		{
		public:
			DeepFirstIterator()=default;
			~DeepFirstIterator()=default;
			DeepFirstIterator& operator++() {
				if (currentPos->children!=nullptr&& currentPos->children->size()>0) {
					currentPos = currentPos->children->at(0);
					
				}
				else
				{
					turnBack();
					
				}
				return *this;
			}
		private:
			NodePos currentPos;
			void turnBack() {
				if (currentPos->parent.lock() == nullptr) {
					currentPos = nullptr;
					return;
				}
				else
				{
					NodePos parent = currentPos->parent.lock();
					if (currentPos->position + 1 == parent->children->end()) {
						currentPos = parent;
						turnBack();
					}
					else
					{
						currentPos = *(currentPos->position + 1);
					}
				}
			}
		};
		class widthFirstIterator

		{
		public:
			~widthFirstIterator()=default;

		private:
			std::queue<NodePos> currentPos;
			widthFirstIterator& operator++() {
				NodePos buffer = currentPos.front();
				currentPos.pop();
				for (NodePos& i : *buffer->children)
				{
					currentPos.push(i);
				}
			}
		};
		ListTree(const T&);
	private:
		NodePos root;
	public:
		//提供节点位置，添加子节点
		void addChild(NodePos pPos,const T& value);
		void linkChild(NodePos parent,NodePos child);
		void remove(NodePos pPos);
		NodePos rootPos();
		void release();
	protected:
		void unsafeLink(NodePos parent, NodePos child);
	
	};
	template<typename T>
	inline void ListTree<T>::release() {
		root = nullptr;
	}

	template<typename T>
	inline ListTree<T>::ListTree(const T& t)
	{
		root = std::make_shared<Node>(t);
	}

	template<typename T>
	inline void ListTree<T>::addChild(NodePos pPos, const T& value)
	{
		if (pPos == nullptr) {
			throw std::runtime_error("无法连接空指针");
		}
		pPos->children->push_back(std::make_shared<Node>(value));
		(*(pPos->children->end() - 1))->parent = pPos;
	}

	template<typename T>
	inline void ListTree<T>::linkChild(NodePos parent, NodePos child)
	{
		if (parent == nullptr) {
			throw std::runtime_error("无法连接空指针");
		}
		if (parent == child) {
			throw std::runtime_error("无法自连接");
		}
		size_t i = 0;
		if (parent->children == nullptr) {
			parent->children = std::make_shared<std::vector<NodePos>>();
		}
		for ( i; i < parent->children->size(); i++)
		{
			if (parent->children->operator[](i) == child) throw std::runtime_error("重复添加");
		}
		if (child != nullptr) {
			parent->children->push_back(child);	
			child->parent = parent;
		}
	}

	template<typename T>
	inline void ListTree<T>::remove(NodePos pPos)
	{
		if (pPos == nullptr) {
			throw std::runtime_error("无法删除空指针");
		}
	
		if (pPos->parent.lock() != nullptr) {
			pPos->parent.lock()->children->insert
				(pPos->parent.lock()->children->end(),pPos->children->begin(), pPos->children->end());
			for (NodePos _pos : *(pPos->children))
			{
				_pos->parent = pPos->parent;
			}
		}
	}

	template<typename T>
	inline typename ListTree<T>::NodePos ListTree<T>::rootPos()
	{
		return root;
	}

	template<typename T>
	inline void ListTree<T>::unsafeLink(NodePos parent, NodePos child)
	{
		if (child != nullptr) {
			parent->children->push_back(child);
			child->parent = parent;
		}
	}

}

