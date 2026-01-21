#pragma once
#include "SearchBinTree.h"
#include<iostream>
namespace Tree {
    //平衡二叉搜索树:基于搜索二叉树
    template<typename Key,typename Value>
    class AVL :
        public SearchBinTree<Key,Value>
    {
    public:
        //平衡二叉树使用的节点
        using AVLNode = std::shared_ptr<typename SearchBinTree<Key, Value>::SearchNode>;
        //添加新元素
        AVLNode insert(const Key& key_pos, const Value& value) override;
        //删除元素 ：基于节点，返回失衡调整后的节点
        AVLNode remove(typename SearchBinTree<Key, Value>::BasicNodePos) override;
        //删除元素 ：基于键值
        void remove(const Key& key_pos) override;
    private:
        bool reSource(typename BinTree<Value>::BasicNodePos buf, typename BinTree<Value>::BasicNodePos  cicQueue[3], int& pPos);
        void spine(int pPos, typename BinTree<Value>::BasicNodePos cicQueue[]);
        void spineLeft(typename BinTree<Value>::BasicNodePos  cicQueue[], int pPos, int pos1);
        void spineRight(typename BinTree<Value>::BasicNodePos  cicQueue[], int pPos, int pos1);
        int getFactor(typename BinTree<Value>::BasicNodePos) const;
    };
        
    template<typename Key, typename Value>
    inline typename AVL<Key, Value>::AVLNode AVL<Key, Value>::insert(const Key& key_pos, const Value& value)
    {
        AVLNode buffer=SearchBinTree<Key, Value>::add(key_pos,value);
        typename BinTree<Value>::BasicNodePos buf = buffer;
        typename BinTree<Value>::BasicNodePos cicQueue[3];

        int pPos = 0;
        if (reSource(buf, cicQueue, pPos)) {
            spine(pPos, cicQueue);
        }
        return buffer;
    }

    template<typename Key, typename Value>
    inline bool AVL<Key, Value>::reSource(typename BinTree<Value>::BasicNodePos buf, typename BinTree<Value>::BasicNodePos cicQueue[3], int& pPos)
    {
        int buffer=0;
        while ((buffer = getFactor(buf)) < 2&&buffer>-2)
        {
            cicQueue[pPos] = buf;
            buf = buf->parent.lock();
            if (buf == nullptr)
                return false;
                pPos++;
            if (pPos == 3)
                pPos = 0;
        }
        cicQueue[pPos] = buf;
        return true;
    }

    template<typename Key, typename Value>
    inline typename AVL<Key, Value>::AVLNode AVL<Key, Value>::remove(typename SearchBinTree<Key,Value>::BasicNodePos Node)
    {
        typename BinTree<Value>::BasicNodePos buf=this->SearchBinTree<Key, Value>::remove(Node);          
        typename BinTree<Value>::BasicNodePos cicQueue[3]{};
        int c = 0;
        /*向上查找失衡点
        *            4
        *           / \
        *          2   6
        *             / \
        *            5   7
        *                 \
        *                  8 
        * 比如在删除 2 后面的 3 之后从 2 开始 查找到失衡点 4 
        * 
        */
        while ((c = getFactor(buf)) < 2 && c > -2)
        {
            buf = buf->parent.lock();
            if (buf == nullptr)
                return std::dynamic_pointer_cast<SearchBinTree<Key, Value>::SearchNode>(buf);
        }      
        /*为了对齐添加从后往前加入
        *            4
        *           / \
        *          2   6
        *             / \
        *            5   7
        *                 \
        *                  8
        * 查找到失衡点 4 加入缓冲之后向下比较 平衡因子 的正负来判断谁更高
        * 将层数高节点的加入缓冲 累计至多 3 个 ：加入 4->6->7 (类似于加入 8 )
        *
        */
        cicQueue[2] = buf;
        if (c < 0) {
            cicQueue[1] = buf->left;
            c = getFactor(cicQueue[1]);
            if (c < 0) {
                cicQueue[0] = buf->left->left;
            }
            else
            {
                cicQueue[0] = buf->left->right;
            }
        }
        else
        {
            cicQueue[1] = buf->right;
            c = getFactor(cicQueue[1]);
            if (c < 0) {
                cicQueue[0] = buf->right->left;
            }
            else
            {
                cicQueue[0] = buf->right->right;
            }
        }

        //进行旋转
        spine(2,cicQueue);
        return std::dynamic_pointer_cast<SearchBinTree<Key,Value>::SearchNode>(buf);
    }

    template<typename Key, typename Value>
    inline void AVL<Key, Value>::remove(const Key& key_pos)
    {
        remove(this->SearchBinTree<Key,Value>::cycFind(key_pos,std::dynamic_pointer_cast<SearchBinTree<Key,Value>::SearchNode>(this->root())));
    }

    template<typename Key, typename Value>
    inline void AVL<Key, Value>::spine(int pPos, typename BinTree<Value>::BasicNodePos cicQueue[])
    {
        int pos1 = pPos - 1 < 0 ? 2 : pPos - 1;
        int pos2 = pos1 - 1 < 0 ? 2 : pos1 - 1;
        if (cicQueue[pPos]->left == cicQueue[pos1]) {

            if (cicQueue[pos1]->left == cicQueue[pos2]) {
                spineRight(cicQueue, pPos, pos1);
            }
            else
            {
                spineLeft(cicQueue,pos1,pos2);
                spineRight(cicQueue,pPos,pos1);
            }
        }
        else
        {
            if (cicQueue[pos1]->right == cicQueue[pos2]) {
                spineLeft(cicQueue, pPos, pos1);
            }
            else
            {
                spineRight(cicQueue, pos1, pos2);
                spineLeft(cicQueue, pPos, pos1);
            }
        }

    }

    template<typename Key, typename Value>
    inline void AVL<Key, Value>::spineLeft(typename BinTree<Value>::BasicNodePos  cicQueue[], int pPos, int pos1)
    {
        typename BinTree<Value>::BasicNodePos buffer = cicQueue[pPos]->parent.lock();
        cicQueue[pPos]->parent.reset();
        cicQueue[pos1]->parent.reset();
        this->linkRightChild(cicQueue[pPos], cicQueue[pos1]->left);
        this->linkLeftChild(cicQueue[pos1], cicQueue[pPos]);
        if (buffer == nullptr) {
            this->root() = cicQueue[pos1];
        }
        else if (buffer->left == cicQueue[pPos])
        {
            this->linkLeftChild(buffer, cicQueue[pos1]);
        }
        else
        {
            this->linkRightChild(buffer, cicQueue[pos1]);
        }
    }

    template<typename Key, typename Value>
    inline void AVL<Key, Value>::spineRight(typename BinTree<Value>::BasicNodePos  cicQueue[], int pPos, int pos1)
    {
        typename BinTree<Value>::BasicNodePos buffer = cicQueue[pPos]->parent.lock();
        cicQueue[pPos]->parent.reset();
        cicQueue[pos1]->parent.reset();
        this->linkLeftChild(cicQueue[pPos], cicQueue[pos1]->right);
        this->linkRightChild(cicQueue[pos1], cicQueue[pPos]);

        if (buffer == nullptr) {
            this->root() = cicQueue[pos1];
        }
        else if (buffer->left == cicQueue[pPos])
        {
            this->linkLeftChild(buffer, cicQueue[pos1]);
        }
        else
        {
            this->linkRightChild(buffer, cicQueue[pos1]);
        }
    }

    template<typename Key, typename Value>
    inline int AVL<Key, Value>::getFactor(typename BinTree<Value>::BasicNodePos pPos) const
    {
        size_t a = pPos->left == nullptr ? 0 : pPos->left->height+1;
        size_t b = pPos->right == nullptr ?  0 : pPos->right->height+1;
        int c = b-a;        
        return c;
    }
    

}

