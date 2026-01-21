#pragma once
#include "BinTree.h"
#include"..\Exception\FindException.h"
namespace Tree {
    // 二叉搜索树（基于 BinTree 实现）:无法找到时抛出Exception::FindException("");
    template<typename T,typename E>
    class SearchBinTree :
        public BinTree<E>
    {
    public:
        struct SearchNode;
        using SearchNodePos = std::shared_ptr<typename SearchBinTree<T, E>::SearchNode>;
        using BasicNodePos = BinTree<E>::BasicNodePos;
        //二叉搜索树的基本节点
        struct SearchNode:
            public BinTree<E>::Node
        {
        public:
            T key_pos;
            ~SearchNode()=default;
            SearchNode(const T& key_pos, const E& value
                , const SearchNodePos& left = nullptr
                , const SearchNodePos& right = nullptr
                , const SearchNodePos& parent = nullptr)
                : key_pos(key_pos) , Node(value,left,right,parent)
            {
            }
            bool operator==(const BinTree<E>::Node& other) override{
                return false;
            }
            bool operator==(const SearchNode& other) {
                return this->key_pos == other.key_pos;
            }
            bool operator==(const T& key_pos) {
                return this->key_pos == key_pos;
            }
        };

        //using SearchBinNodePos = Sear

        SearchBinTree() = default;
        //添加二分节点 key:键，value:值,返回插入位置
        virtual SearchNodePos add(const T& key_pos,const E& value);

        //按照键进行二分查找：不可修改
        const E& cycFind(const T& key_pos) const;

        //按照键进行二分查找：可修改
        E& cycFind(const T& key_pos);

        //统一【】的行为：不可修改
        E& operator[](const T& key_pos);

        //统一【】的行为：可修改
        const E& operator[](const T& key_pos) const;

        //移除元素：通过键值
        virtual void remove(const T& key_pos);

        //移除元素，通过节点位置:返回下一个可用位置，左子树优先
        virtual SearchNodePos remove(BasicNodePos pPos);
    protected:
        SearchNodePos cycFind(const T& key_pos, SearchNodePos pPos) const;
    private:
        SearchNodePos match(SearchNodePos pPos,const E& key_pos, const T& value);
    };
  
    template<typename T, typename E>
    inline typename SearchBinTree<T, E>::SearchNodePos SearchBinTree<T, E>::add(const T& key_pos, const E& value)
    {
        if (BinTree<E>::root() == nullptr) {
            SearchNodePos buffer=std::make_shared<SearchBinTree<T, E>::SearchNode>(key_pos, value);
            BinTree<E>::root() = buffer;
            return  buffer;
        }
        else
        {
           return  match(std::dynamic_pointer_cast<SearchBinTree<T, E>::SearchNode>(BinTree<E>::root()), key_pos, value);
        }

    }
    template<typename T, typename E>
    inline const E& SearchBinTree<T, E>::cycFind(const T& key_pos)const
    {
       SearchNodePos buffer = std::dynamic_pointer_cast<SearchNode>(BinTree<E>::root());
       return cycFind(key_pos,buffer)->value;
    }
    template<typename T, typename E>
    inline E& SearchBinTree<T, E>::cycFind(const T& key_pos)
    {
        SearchNodePos buffer = std::dynamic_pointer_cast<SearchNode>(BinTree<E>::root());
        return cycFind(key_pos, buffer)->value;
    }
    //不断二分查找
    template<typename T, typename E>
    inline typename SearchBinTree<T, E>::SearchNodePos SearchBinTree<T, E>::cycFind(const T& key_pos, SearchNodePos pPos) const 
    {
        if (pPos == nullptr) {
            throw std::runtime_error("空指针：可能父指针转换失败");
        }
        else
        {
            if ((*pPos) == key_pos) {
                return pPos;
            }
            if (key_pos < pPos->key_pos) {
                if (pPos->left == nullptr) {
                    throw std::runtime_error("查找信息不存在");
                }
                else
                {
                    SearchNodePos buffer = std::dynamic_pointer_cast<SearchNode>(pPos->left);
                    return cycFind(key_pos, buffer);
                }
            }
            else
            {
                if (pPos->right == nullptr) {
                    throw std::runtime_error("查找信息不存在");
                }
                else
                {
                    SearchNodePos buffer = std::dynamic_pointer_cast<SearchNode>(pPos->right);
                    return cycFind(key_pos, buffer);
                }
            }
        }
    }
    template<typename T, typename E>
    inline E& SearchBinTree<T, E>::operator[](const T& key_pos)
    {
        return cycFind(key_pos);
    }
    template<typename T, typename E>
    inline const E& SearchBinTree<T, E>::operator[](const T& key_pos) const
    {
        return cycFind(key_pos);
    }
    template<typename T, typename E>
    inline void SearchBinTree<T, E>::remove(const T& key_pos)
    {
        remove(cycFind(key_pos, std::dynamic_pointer_cast<SearchNode>(BinTree<E>::root())));
    }
    
    template<typename T, typename E>
    inline typename SearchBinTree<T, E>::SearchNodePos SearchBinTree<T, E>::remove(BasicNodePos pPos)
    {
        if (pPos == nullptr) throw std::runtime_error("空指针：在删除节点时检测");
        std::shared_ptr<BinTree<E>::Node> buffer = pPos;
        std::shared_ptr<BinTree<E>::Node> b_parent = pPos->parent.lock();
        std::shared_ptr<BinTree<E>::Node> b_left = pPos->left;
        std::shared_ptr<BinTree<E>::Node> b_right = pPos->right;
        //左节点为空时
        if(b_left == nullptr)
        {
            /*
            * 比如树 :
            *         a
            *          \
            *           c
            *          / \
            *         e   f
            * 此时删除a时就会c直接代替a
            */
            pPos = b_right;
            b_left = b_parent;
        }
        //右为空和上面类似
        else if(b_right == nullptr)
        {
            pPos = b_right;
            b_left = b_parent;
        }
        //左右都不为空时节点不为空时
        else {
            /*比如树删除a节点：
            *       a
            *     /   \
            *    b     c
            *     \   / \
            *      f g   h
            *     /
            *    i
            * 在a的左节点进行b->f的查找用于替换a的节点并且记录它的位置信息：
            * 左：f,父：b
            */
            while (b_left->right != nullptr)
            {
                b_left = b_left->right;
            }
            std::shared_ptr<BinTree<E>::Node> b_b_left = b_left->left;
            std::shared_ptr<BinTree<E>::Node> b_b_parent = b_left->parent.lock();
            /*
            * 防止树删除a节点 a
            *                / \
            *               b   c
            *              /
            *            d
            * b_b_parent为要删除的a的情况
            * 此时要让b的左为b_b_left,右为b_right(如果 b_right 存在)
            * 结果：
            *         b
            *        / \
            *       d   c
            */           
            if (b_b_parent == pPos) {
                BinTree<E>::linkRightChild(b_left, b_right);
                pPos = b_left;
            }
            /*一般删除a节点：
           *       a
           *     /   \
           *    b     c
           *     \   / \
           *      f g   h
           *     /
           *    i
           * 再用 f 替换 a 之后将b_b_left:i接在b->right上面（考虑b_b_left不存在的情况）
           * 结果：
           *       f
           *     /   \
           *    b     c
           *     \   / \
           *      i g   h 
           */
            else
            {
            BinTree<E>::linkRightChild(b_b_parent,b_b_left);
            BinTree<E>::linkLeftChild(b_left,pPos->left);
            BinTree<E>::linkRightChild(b_left,b_right);
            pPos = b_left;
            b_left = b_b_parent;
            } 
        }

        //开始向上连接
        //b_parent为空说明删除节点为根节点
        if (b_parent == nullptr) {
            BinTree<E>::root() = pPos;
            pPos->parent = b_parent;
        }
        //判断删除节点是左还是右节点
        else if (b_parent->left == buffer) {
            BinTree<E>::linkLeftChild(b_parent,pPos);
        }
        else
        {
            BinTree<E>::linkRightChild(b_parent,pPos);
        }
        return std::dynamic_pointer_cast<SearchNode>(b_left);
               
    }

    template<typename T, typename E>
    inline typename SearchBinTree<T, E>::SearchNodePos SearchBinTree<T, E>::match(SearchNodePos pPos, const E& key_pos, const T& value)
    {
        if (pPos == nullptr) throw std::runtime_error("空指针");
        if(key_pos<pPos->key_pos){
            if (pPos->left == nullptr) {
                SearchNodePos buffer = std::make_shared<SearchNode>(key_pos, value);
                BinTree<E>::linkLeftChild(pPos,buffer);
                return buffer;
            }
            else
            {
                return match(std::dynamic_pointer_cast<SearchBinTree<T, E>::SearchNode>(pPos->left),key_pos,value);
            }
        }
        else
        {
            if (pPos->right == nullptr) {
                SearchNodePos buffer = std::make_shared<SearchNode>(key_pos, value);
                BinTree<E>::linkRightChild(pPos, buffer);
                return buffer;
            }
            else
            {
                return match(std::dynamic_pointer_cast<SearchBinTree<T, E>::SearchNode>(pPos->right), key_pos, value);
            }
        }
    }
}

