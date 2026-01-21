#pragma once
#include<vector>
#include<memory>
#include<algorithm>
#include <stdexcept>

namespace Tree {
	//B-T树
	template<typename T,typename E>
	class BTree
	{
	private:
		struct BNodeList;
		//单个节点，存储子节点数组，键和值
		struct BNode
		{	
		public:
			std::unique_ptr<T> key;
			std::unique_ptr<E> value;	
			std::shared_ptr<BNodeList> cList;

			BNode(const T& key,const E& value)
				: key(std::make_unique<T>(key)), value(std::make_unique<E>(value))
			{
			}
			BNode() {};
			bool operator==(const T & key) {
				if (this->key == nullptr) return false;
				else return (*this->key) == key;			
			}
			BNode& operator=(BNode& bNode) {
				key = std::move(bNode.key);
				value = std::move(bNode.value);
				return *this;
			}
		};

		//记录最大存储值+2
		size_t dSize = 6;
		//记录中间值
		size_t mSize = 3;

		using Iterator = typename std::vector<std::shared_ptr<BNode>>::iterator;
		using BListPos = std::shared_ptr<BNodeList>;
		using BList= std::vector<std::shared_ptr<BNode>>;
		using BNodePos = std::shared_ptr<BNode>;

		//单个封装节点的数组，其存储节点数组，
		//弱提供父数组的位置信息，和对应迭起器
		struct BNodeList
		{		
		public:
			std::vector<std::shared_ptr<BNode>>  lists;
			std::weak_ptr<BNodeList>  pLists;
			Iterator pPos;
			BNodeList(const std::vector<std::shared_ptr<BNode>>& lists, const std::shared_ptr<BNodeList> pLists)
				: lists(lists), pLists(pLists)
			{
			}
			BNodeList() = default;
		};	
		//存储的更节点
		std::shared_ptr<BNodeList> rList;
	public:
		//默认构造，最大存储量为 4（用于测试）
		BTree()=default;
		//构造，设置最大存储量：参考设置为 偶数 （1000~10000之间）
		BTree(size_t dSize);
		//插入值。需要提供键值和值
		void insert(const T& key,const E& value);
		//删除基于键值，没有找到就抛出异常
		void remove(const T& key);
		//查找基于键值
		const E& find(const T& key) const;
		//查找基于键值
		E& find(const T& key);

	private:
		Iterator insertPos(const T& key,BListPos& pList) const;
		Iterator cycFind(const T& key,BListPos& pList) const;
		bool fitByMove(BListPos& pList);
		void fitByDelete(BListPos& pList);
		void insert(BListPos pList, Iterator pPos,BNodePos&& value);
		void insert(BListPos pList, Iterator pPos,BListPos&& value);
		void removeLeaf(BListPos list,Iterator pos);
		void removeNode(BListPos list, Iterator pos);
	};
	template<typename T, typename E>
	inline BTree<T, E>::BTree(size_t dSize)
		:dSize(dSize+2),mSize((dSize+2)/2)
	{
		
	}

	template<typename T, typename E>
	inline const E& BTree<T, E>::find(const T& key) const {
		BListPos rootLP = rList;
		Iterator iterator = this->cycFind(key,rootLP);
		return (*(*iterator)->value);
	}

	template<typename T, typename E>
	inline E& BTree<T, E>::find(const T& key)
	{
		BListPos rootLP = rList;
		Iterator iterator = this->cycFind(key, rootLP);
		return (*(*iterator)->value);
	}

	template<typename T, typename E>
	inline typename  BTree<T, E>::Iterator BTree<T, E>::insertPos(const T& key, BListPos& pList) const
	{
		//用二分查找找到第一个大于它的值
		Iterator iterator = std::lower_bound(pList->lists.begin(), pList->lists.end(), key
			, [](const BNodePos a,const T& key ) {
				if (a->key == nullptr) return true;
				return *(a->key) < key;
			});
		//判断是否到根节点，（-1防止访问溢出）
		if ((*(iterator-1))->cList!=nullptr) {
			--iterator;
			pList = (*iterator)->cList;
			return insertPos(key,pList);
		}
		else
		{
			return iterator;
		}
	}

	template<typename T, typename E>
	inline typename BTree<T, E>::Iterator BTree<T, E>::cycFind(const T& key, BListPos& pList) const
	{
		Iterator iterator = std::lower_bound(pList->lists.begin(), pList->lists.end(), key
			, [](const BNodePos a, const T& key) {
				if (a->key == nullptr) return true;
				return *(a->key) < key;
			});
		if (iterator != pList->lists.end()&& (*(*iterator)) == key) {
				return iterator;
		}

		if ((*(iterator - 1))->cList != nullptr) {
			--iterator;
			pList = (*iterator)->cList;
			return insertPos(key, pList);
		}
		else
		{
			throw std::runtime_error("未找到");
		}
	}
	//通过进行旋转操作，进行平衡
	template<typename T, typename E>
	inline bool BTree<T, E>::fitByMove(BListPos& selfList)
	{
		/*
		*				#5		10		    15
		*			   /   	|		  |	        \	
		*		  #1 2   ->#6     #11 12  13        #16 17
		*        / |  \   / \   /    |  |  \       /  |  \
		*       a   b  c d   e  f  g    h   i     j   k   l
		*						TO
		*				#5		11		15
		*			   /   	|		|	  \	
		*		  #1 2    #6 10    #12 13   #16 17
		*         / | \   / | \   /  |  \  /  |  \
		*		 a  b  c  d e  f  g  h   i j  k   l
		* 
		*        
		*/
		if (selfList->pPos + 1 != selfList->pLists.lock()->lists.end()
			&&(*(selfList->pPos + 1))->cList->lists.size()>=dSize)
		{		
			//11
			BNodePos broNP = *((*(selfList->pPos + 1))->cList->lists.begin() + 1);
			//10->#
			BNodePos broRNP = *((*(selfList->pPos + 1))->cList->lists.begin());
			//10
			BNodePos parNP = *(selfList->pPos);
			//移除 11
			(*(selfList->pPos + 1))->cList->lists
				.erase(((*(selfList->pPos + 1))->cList->lists.begin() + 1));

			//设置 10
			selfList->lists.push_back(std::make_shared<BNode>());
			*selfList->lists.at(selfList->lists.size() - 1) = *parNP;

			selfList->lists.at(selfList->lists.size() - 1)->cList=broRNP->cList;
			if (selfList->lists.at(selfList->lists.size() - 1)->cList != nullptr) {
				selfList->lists.at(selfList->lists.size() - 1)->cList->pLists = selfList;
				selfList->lists.at(selfList->lists.size() - 1)->cList->pPos = selfList->lists.end() - 1;
			}
			//设置 11
			*parNP = *broNP;

			//设置 #
			broRNP->cList = broNP->cList;
			if (broRNP->cList != nullptr) {
				broRNP->cList->pLists = (*(selfList->pPos + 1))->cList;
				broRNP->cList->pPos = (*(selfList->pPos + 1))->cList->lists.begin();
			}
			return true;
		}
		/*
		*				 #5		10		   15
		*			   /   	|		  |	        \
		*		  #1 2 3  ->#6     #11 12        #16 17
		*        /  | | \   / \   /   |   \     /   |  \
		*       a  b  c  d e   f g    h    i   j    k   l
		* 
		*						TO
		* 
		*				 #3		 10		      15
		*			   /   	|		    |	        \
		*		  #1 2     #5 6       #11 12        #16 17
		*        / |  \    / | \     /   |   \     /  |  \
		*       a  b   c  d  e  f   g    h    i   j   k   l
		*/
		else if(selfList->pPos!= selfList->pLists.lock()->lists.begin()
			&& (*(selfList->pPos))->cList->lists.size() >= dSize)
		{
			//3
			BNodePos broNP = *((*(selfList->pPos -1))->cList->lists.end() - 1);
			//5
			BNodePos parNP = *(selfList->pPos);

			//移除 3
			(*(selfList->pPos - 1))
				->cList->lists
				.pop_back();

			//添加一个 # 并设置其孩子
			selfList->lists.insert(selfList->lists.begin(), std::make_shared<BNode>());

			selfList->lists.at(0)->cList = broNP->cList;
			if (broNP->cList!=nullptr) {
				broNP->cList->pLists = selfList;
				broNP->cList->pPos = selfList->lists.begin();
			}
			//将第二个 # 设置为 5
			*selfList->lists.at(1) = *parNP;
			//将父节点设置为 3
			*parNP = *broNP;
			return true;
		}
		return false;
	}
	//通过进行合并操作，进行平衡
	template<typename T, typename E>
	inline void BTree<T, E>::fitByDelete(BListPos& selfList)
	{
		/*
		*				#5		10		    15
		*			   /   	|		  |	        \
		*		  #1 2   ->#6     #11 12          #16 17
		*        / |  \   / \     /  |  \         /  |  \
		*       a   b  c d   e   f   g   h       i   j   k
		* 
		*						TO
		* 
		*				  #5	    15
		*			   /   	    |       \
		*		  #1 2    #6 10 11 12      #16 17      
		*         / | \   / |  |  |  \     / |  \  
		*		 a  b  c d  e  f  g   h i    j   k   
		* 
		*						OR
		* 
		*			        #10		           15
		*			   /   	       |	        \
		*		  #1 2 5 6      #11 12          #16 17
		*        / |  | | \     /  |  \         /  |  \
		*       a  b  c d  e   f   g   h       i   j   k
		*/
		BNodePos parNPE;
		BNodePos parNP;
		if (selfList->pPos != selfList->pLists.lock()->lists.begin())
		{
			parNPE = *(selfList->pPos - 1);
			parNP = *(selfList->pPos);	
			//删除5
			selfList->pLists.lock()->lists.erase(selfList->pPos);
			
		}
		else
		{
			parNPE = *(selfList->pPos);
			parNP = *(selfList->pPos + 1);		
			//删除10
			selfList->pLists.lock()->lists.erase(selfList->pPos+1);
		}
		//5/10加入#/5的子数组
		parNPE->cList->lists.push_back(parNP);

		//将5/10的子数组加入#/5的子数组中
		Iterator i = parNPE->cList->lists.insert(parNPE->cList->lists.end(), parNP->cList->lists.begin() + 1, parNP->cList->lists.end());
			
		parNP->cList = selfList->lists[0]->cList;
		//设置5/10 的 子数组
		if (parNP->cList != nullptr) {
			parNP->cList->pLists = parNPE->cList;
			parNP->cList->pPos = parNPE->cList->lists.end() - 1;
		}
		//设置父关系
		if (parNPE->cList != nullptr && parNPE->cList->lists[0]->cList != nullptr) {
			for (i; i != parNPE->cList->lists.end(); ++i)
			{
				(*i)->cList->pLists = parNPE->cList;
				(*i)->cList->pPos = i;
			}
		}

		if (selfList->pLists.lock()->lists.size()>1 && selfList->pLists.lock()->lists.size()<mSize) {
			BListPos parLP = selfList->pLists.lock();
			bool a = fitByMove(parLP);
			if (!a) {
				fitByDelete(parLP);
			}
		}
		else if(selfList->pLists.lock()->lists.size() <= 1)
		{
			rList = selfList;
		}
	}

	template<typename T, typename E>
	inline void BTree<T, E>::insert(const T& key, const E& value)
	{
		if (rList == nullptr) {
			rList = std::make_shared<BNodeList>();
			rList->lists.reserve(dSize);
			rList->lists.push_back(std::make_shared<BNode>());
			rList->lists.push_back(std::make_shared<BNode>(key,value));
		}
		else
		{
			BListPos pList = rList;
			Iterator iterator = insertPos(key,pList);
			insert(pList,iterator,std::make_shared<BNode>(key, value));
		}

	}

	template<typename T, typename E>
	inline void BTree<T, E>::remove(const T& key) {
		BListPos list = rList;
		Iterator pos = cycFind(key,list);
		if ((*pos)->cList == nullptr) {
			removeLeaf(list,pos);
		}
		else
		{
			removeNode(list,pos);
		}
	}

	template<typename T, typename E>
	inline void BTree<T, E>::insert(BListPos pList, Iterator pPos, BNodePos&& value)
	{
		pList->lists.insert(pPos, std::move(value));
		//如果超过上限
		if (pList->lists.size() >= dSize) {
			//创建分块
			BListPos list1= std::make_shared<BNodeList>();
			list1->lists.reserve(dSize);
			BListPos list2= std::make_shared<BNodeList>();
			list2->lists.reserve(dSize);
			BListPos list3= std::make_shared<BNodeList>();
			list3->lists.reserve(dSize);

			/*
			*                        # 1
			*	# 1 2 3 4 5 ->       / \
			*					# 1 2  # 4 5			
			*/

			list1->lists.insert(list1->lists.end(),pList->lists.begin(), pList->lists.begin()+mSize);

			list2->lists.push_back(std::make_shared<BNode>());
			list2->lists.insert(list2->lists.end(), pList->lists.begin() + mSize+1, pList->lists.end());

			list3->lists.push_back(std::make_shared<BNode>());
			list3->lists.push_back(*(pList->lists.begin() + mSize));

			list3->lists[1]->cList = list2;
			list3->lists[0]->cList = list1;

			if (pList->pLists.lock() == nullptr) {
				list3->lists[0]->cList->pLists=list3;
				list3->lists[0]->cList->pPos=list3->lists.begin();

				list3->lists[1]->cList->pPos=list3->lists.begin()+1;
				list3->lists[1]->cList->pLists=list3;
				rList = list3;
			}
			else
			{
				insert(pList->pLists.lock(), pList->pPos, std::move(list3));
			}

		}
	}

	template<typename T, typename E>
	inline void BTree<T, E>::insert(BListPos pList, Iterator pPos, BListPos&& value)
	{
		/*
		*		 # 3            #-5   0              6
	  	*       /  \      +    /  \    \              \
		*	# 1 2  # 4 5      ...  ...  # 1 2 3 4 5    ...
		*          
		*					to
		*
		*			# -5   0      3       6
		*          /   \    \      \       \
		*         ...   ...  # 1 2  # 4 5   ...
		*/

		(*pPos)->cList = value->lists.at(0)->cList;
		value->lists.at(0)->cList->pLists = pList;
		value->lists.at(0)->cList->pPos = pPos;
		++pPos;

		pPos=pList->lists.insert(pPos,std::move(value->lists.at(1)));
		(*pPos)->cList->pLists = pList;
		(*pPos)->cList->pPos = pPos;

		if (pList->lists.size() >= dSize) {

			//创建分块
			BListPos list1 = std::make_shared<BNodeList>();
			list1->lists.reserve(dSize);
			BListPos list2 = std::make_shared<BNodeList>();
			list2->lists.reserve(dSize);
			BListPos list3 = std::make_shared<BNodeList>();
			list3->lists.reserve(dSize);

			/*
			*                                               #3
			*	 #1  2  3  4  5                 ->       /     \
			*	/ |  |  |  |   \				      # 1 2      #4 5
			*  0) 1) 3) 4) 5)   6)                    / |  \    / | \
			*								         0) 1)  2) 3) 4) 5)
			*/
			list1->lists.insert(list1->lists.end(), pList->lists.begin(), pList->lists.begin() + mSize);
			for (Iterator i = list1->lists.begin(); i != list1->lists.end(); i++)
			{
				(*i)->cList->pLists = list1;
				(*i)->cList->pPos = i;
			}

			list2->lists.push_back(std::make_shared<BNode>());
			list2->lists.at(0)->cList = (*(pList->lists.begin() + mSize))->cList;
			list2->lists.insert(list2->lists.end(), pList->lists.begin() + mSize + 1, pList->lists.end());
			for (Iterator i = list2->lists.begin(); i != list2->lists.end(); i++)
			{
				(*i)->cList->pLists = list2;
				(*i)->cList->pPos = i;
			}
			

			list3->lists.push_back(std::make_shared<BNode>());
			list3->lists.push_back(*(pList->lists.begin() + mSize));

			list3->lists[1]->cList = list2;
			list3->lists[0]->cList = list1;

			//依旧判断
			if (pList->pLists.lock() == nullptr) {

				list3->lists[0]->cList->pLists = list3;
				list3->lists[0]->cList->pPos = list3->lists.begin();

				list3->lists[1]->cList->pPos = list3->lists.begin() + 1;
				list3->lists[1]->cList->pLists = list3;

				rList = list3;
			}
			else
			{
				insert(pList->pLists.lock(), pList->pPos, std::move(list1));
			}

		}
	}

	template<typename T, typename E>
	inline void BTree<T, E>::removeLeaf(BListPos list, Iterator pos)
	{
		list->lists.erase(pos);
		if (list->lists.size() < mSize) {
			if (list->pLists.lock() != nullptr) {
				bool a = fitByMove(list);
				if (!a) {
					fitByDelete(list);
				}
			}
		}
	}

	template<typename T, typename E>
	inline void BTree<T, E>::removeNode(BListPos list, Iterator pos)
	{
		BListPos leftCLP = (*(pos - 1))->cList;
		BListPos rightCLP = (*pos)->cList;
		size_t L = leftCLP->lists.size()-1;
		size_t R = rightCLP->lists.size()-1;
		if (L >= R) 
		{
			while (leftCLP->lists.at(R)->cList!=nullptr)
			{
				leftCLP = leftCLP->lists.at(R)->cList;
			}
			(*(*pos))=(*leftCLP->lists.at(R));
			removeLeaf(leftCLP,leftCLP->lists.end()-1);
		}
		else
		{
			while (rightCLP->lists.at(0)->cList != nullptr)
			{
				rightCLP = leftCLP->lists.at(0)->cList;
			}
			(*(*pos)) = (*rightCLP->lists.at(1));
			removeLeaf(rightCLP,rightCLP->lists.begin()+1);
		}
	}
}

