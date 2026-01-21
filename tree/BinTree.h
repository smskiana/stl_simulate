#pragma once
#include<memory>
#include<stack>
#include<stdexcept>
namespace Tree {
	//基本二叉树
	template<typename T>
	class BinTree
	{
	public:
		struct Node;	
		using BasicNodePos = std::shared_ptr<Node>;
		//单个节点
		struct Node
		{
		public:
			T value;
			size_t height=0;
			BasicNodePos left;
			BasicNodePos right;
			std::weak_ptr<Node> parent;
			Node(const T& value
				, const BasicNodePos& left = nullptr
				, const BasicNodePos& right = nullptr
				, const BasicNodePos& parent = nullptr)
				: left(left), right(right), parent(parent), value(value)
			{
			}
			Node(const Node& other) :left(std::make_shared<Node>(*(other.left)))
				, right(std::make_shared<Node>(*(other.right)))
				, parent(other.parent),value(other.value){
			}
			virtual bool operator==(const Node& other) {
				return this->value == other.value;
			}
		
		};
	
		~BinTree() = default;
		BinTree() = default;
		BinTree(const T& value);
		BasicNodePos& root();
		const BasicNodePos& root() const;
		//修改根植
		void setRootValue(const T& value);
		BasicNodePos getLeftChild(BasicNodePos Node);
		BasicNodePos getRightChild(BasicNodePos Node);
		BasicNodePos getParentChild(BasicNodePos Node);
		//add为增加如果存在报错，link是直接链接
		void addLeftChild(BasicNodePos pPos,const T& value);
		void addRightChild(BasicNodePos pPos,const T& value);
		void linkLeftChild(BasicNodePos pPos, BasicNodePos Node);
		void linkRightChild(BasicNodePos pPos, BasicNodePos Node);
		void erase(BasicNodePos pPos);
		//前序迭代器 ,接受节点
		class BasPreOrderIterator {
			BasicNodePos pPos;
		public:
			BasPreOrderIterator(const BasicNodePos& pPos)
				: pPos(pPos)
			{
			}
			BasPreOrderIterator& operator++() {
				if (pPos == nullptr)
					throw std::runtime_error("指针为空，无法移动");
				else if (pPos->left != nullptr)
					pPos = pPos->left;
				else if (pPos->right != nullptr)
					pPos = pPos->right;
				else
				{	
					fitPos();
					return *this;
				}
				return *this;
			}
			BasPreOrderIterator operator++(int i) {
				BasicNodePos buffer = pPos;
				if (pPos == nullptr)
					throw std::runtime_error("指针为空，无法移动");
				else if (pPos->left != nullptr)
					pPos = pPos->left;
				else if (pPos->right != nullptr)
					pPos = pPos->right;
				else
				{
					fitPos();
					return buffer;
				}
				return buffer;
			}
			const T& operator*() const{
				return pPos->value;
			}
			bool operator!=(const BasPreOrderIterator& other) {
				return this->pPos != other.pPos;
			}
			bool operator!=(BasicNodePos pPos) {
				return this->pPos != pPos;
			}
			BasicNodePos getPtr() {
				return pPos;
			}
		private:
			void fitPos()
			{
				BasicNodePos buffer = pPos->parent.lock();
				if (buffer == nullptr) {
					pPos = nullptr;
					return;
				}
				if (buffer->right != pPos&&buffer->right!=nullptr) {
					pPos = buffer->right;
					return;
				}
				else
				{
					pPos = buffer;
					fitPos();
				}
			}

		};
		//中序迭代器 ，接受节点自行调整
		class BasInOrderIterator {
			BasicNodePos pPos;
			std::stack<BasicNodePos> sta;
		public:
			BasInOrderIterator(const BasicNodePos& pPos)
				: pPos(pPos)
			{
				fitPos();
			}
			BasInOrderIterator& operator++(){
				sta.pop();
				if (pPos->right != nullptr) {
					pPos = pPos->right;
					fitPos();
				}
				else if (sta.size() == 0) {
					pPos = nullptr;
				}
				else
				{
					pPos = sta.top();
				}
				return *this;
			}
			BasInOrderIterator operator++(int) {
				BasicNodePos buffer = pPos;
				sta.pop();
				if (pPos->right != nullptr) {
					pPos = pPos->right;
					fitPos();
					return buffer;
				}
				if (sta.size() == 0) {
					pPos = nullptr;
					return buffer;
				}
				pPos = sta.top();
				return buffer;
			}
			bool operator!=(const BasInOrderIterator& other) {
				return this->pPos != other.pPos;
			}
			bool operator!=(BasicNodePos pPos) {
				return this->pPos != pPos;
			}
			const T& operator*() const {
				return pPos->value;
			}
			BasicNodePos getPtr() {
				return pPos;
			}
		private:
			void fitPos()
			{
				sta.push(pPos);
				while (pPos->left != nullptr)
				{
					pPos = pPos->left;
					sta.push(pPos);
				}
			}

		};
		//后序迭代器 ，接受节点自行调整
		class BasPoOrderIterator {
			BasicNodePos pPos;
			std::stack<BasicNodePos> sta;
		public:
			BasPoOrderIterator(const BasicNodePos& pPos)
				: pPos(pPos)
			{
				fitPos();
			}
			BasPoOrderIterator& operator++() {
				if (pPos == nullptr)
					throw std::runtime_error("指针为空，无法移动");
				sta.pop();
				if (sta.size() == 0) {
					pPos = nullptr;
					return *this;
				}
				BasicNodePos buffer = sta.top();
				if (buffer->right != nullptr && buffer->right != pPos) {
					pPos = buffer->right;
					fitPos();
				}
				else
				{
					pPos = buffer;
				}
				return *this;
			}
			BasPoOrderIterator operator++(int i) {
				BasicNodePos buf = pPos;
				if (pPos == nullptr)
					throw std::runtime_error("指针为空，无法移动");
				sta.pop();
				if (sta.size() == 0) {
					pPos = nullptr;
					return buf;
				}
				BasicNodePos buffer = sta.top();
				if (buffer->right != nullptr && buffer->right != pPos) {
					pPos = buffer->right;
					fitPos();
				}
				else
				{
					pPos = buffer;
				}
				return buf;
			}
			const T& operator*() const {
				return pPos->value;
			}
			bool operator!=(const BasPoOrderIterator& other) {
				return this->pPos != other.pPos;
			}
			bool operator!=(BasicNodePos pPos) {
				return this->pPos != pPos;
			}
			BasicNodePos getPtr() {
				return pPos;
			}
		private:
			void fitPos()
			{
				sta.push(this->pPos);
				while (this->pPos->left != nullptr)
				{
					this->pPos = this->pPos->left;
					sta.push(this->pPos);
				}
				while (this->pPos->right != nullptr)
				{
					this->pPos = this->pPos->right;
					sta.push(this->pPos);
				}
			}

		};

	private:
		void fitHeight(std::shared_ptr<Tree::BinTree<T>::Node>& pPos);
		BasicNodePos m_root;
	};
	template<typename T>
	inline BinTree<T>::BinTree(const T& value)
		:m_root(std::make_shared<Node>(value))
	{
	}

	template<typename T>
	inline std::shared_ptr<typename BinTree<T>::Node>& BinTree<T>::root()
	{
		return m_root;
	}

	template<typename T>
	inline const std::shared_ptr<typename BinTree<T>::Node>& BinTree<T>::root() const
	{
		return m_root;
	}

	template<typename T>
	inline void BinTree<T>::setRootValue(const T& value)
	{
		if (m_root==nullptr)
		{
			m_root=std::make_shared<typename BinTree<T>::Node>(value);
			m_root->height++;
		}
		else
		{
			m_root->value=value;
		}
	}

	template<typename T>
	inline typename BinTree<T>::BasicNodePos BinTree<T>::getLeftChild(typename BasicNodePos Node)
	{
		if (Node != nullptr)
			return Node->left;
		else
			throw std::runtime_error("无法通过空指针访问左子节点");
	}

	template<typename T>
	inline typename BinTree<T>::BasicNodePos BinTree<T>::getRightChild(BasicNodePos Node)
	{
		if (Node != nullptr)
			return Node->right;
		else
			throw std::runtime_error("无法通过空指针访问右子节点");
	}

	template<typename T>
	inline typename BinTree<T>::BasicNodePos BinTree<T>::getParentChild(BasicNodePos Node)
	{
		if (Node != nullptr)
			return (Node->parent).lock();
		else
			throw std::runtime_error("无法通过空指针访问父节点");
	}

	template<typename T>
	inline void BinTree<T>::addLeftChild(BasicNodePos pPos, const T& value)
	{
		if (pPos == nullptr)
			throw std::runtime_error("无法给空指针赋值");
		if (pPos->left == nullptr) {
			pPos->left = std::make_shared<Node>(value);
			pPos->left->parent = pPos;
			fitHeight(pPos);
		}
		else
			throw std::runtime_error("已存在左子树");
	}

	template<typename T>
	inline void BinTree<T>::addRightChild(BasicNodePos pPos, const T& value)
	{
		if (pPos == nullptr)
			throw std::runtime_error("无法给空指针赋值");
		if (pPos->right == nullptr) {
			pPos->right = std::make_shared<Node>(value);
			pPos->right->parent = pPos; 
			fitHeight(pPos);
		}			
		else
			throw std::runtime_error("已存在右子树");
	}

	template<typename T>
	inline void BinTree<T>::fitHeight(std::shared_ptr<Tree::BinTree<T>::Node>& pPos)
	{
		BasicNodePos buffer=pPos;
		while (buffer != nullptr)
		{
			size_t a = buffer->right == nullptr ? 0 : buffer->right->height+1;
			size_t b = buffer->left == nullptr ? 0 : buffer->left->height+1;
			size_t c = std::max(a, b);
			if (buffer->height == c) break;
			buffer->height = c;
			buffer = buffer->parent.lock();
		}
	}

	template<typename T>
	inline void BinTree<T>::linkLeftChild(BasicNodePos pPos, BasicNodePos Node)
	{
		if (pPos == nullptr)
			throw std::runtime_error("无法连接到空指针");	
		if(pPos==Node)
			throw std::runtime_error("无法自连接");
		if (Node != nullptr) {
			Node->parent = pPos;
			pPos->left = Node;
		}
		else
		{
			pPos->left = nullptr;
		}
		fitHeight(pPos);
	}

	template<typename T>
	inline void BinTree<T>::linkRightChild(BasicNodePos pPos, BasicNodePos Node)
	{
		if (pPos == nullptr)
			throw std::runtime_error("无法连接到空指针");
		if (pPos == Node)
			throw std::runtime_error("无法自连接");

		if (Node != nullptr) {
			pPos->right = Node;
			Node->parent = pPos;
		}
		else
		{
			pPos->right = nullptr;
		}
		fitHeight(pPos);
	}

	template<typename T>
	inline void BinTree<T>::erase(BasicNodePos pPos)
	{
		BasicNodePos parent=pPos->parent.lock();
		BasicNodePos left=pPos->left;
		BasicNodePos right=pPos->right;
		if (left != nullptr) {

		}
		else if(right!=nullptr)
		{

		}
		else
		{
			if (parent == nullptr) {
				root() = nullptr;
			}
			else
			{
				parent->height--;
				fitHeight(parent);
			}
		}
	}


}
