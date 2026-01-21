#pragma once
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace fake {

    template<typename T>
    class list
    {
    private:
        struct Node {
            T data;
            Node* prev;
            Node* next;

            Node() : prev(nullptr), next(nullptr) {} // 哨兵节点使用
            Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
            Node(T&& value) : data(std::move(value)), prev(nullptr), next(nullptr) {}
        };

        Node* head_; // 哨兵节点
        size_t size_;

        inline void link_nodes(Node* left, Node* right) {
            if (left) left->next = right;
            if (right) right->prev = left;
        }

    public:
       
        class iterator
        {
        private:
            Node* node_;
        public:
            iterator(Node* node) : node_(node) {}
            iterator(const iterator& other) : node_(other.node_) {}

            iterator& operator++() { node_ = node_->next; return *this; }       // 前置++
            iterator operator++(int) { iterator tmp(*this); node_ = node_->next; return tmp; } // 后置++
            iterator& operator--() { node_ = node_->prev; return *this; }       // 前置--
            iterator operator--(int) { iterator tmp(*this); node_ = node_->prev; return tmp; } // 后置--

            T& operator*() { return node_->data; }
            T* operator->() { return &node_->data; }

            bool operator==(const iterator& other) const { return node_ == other.node_; }
            bool operator!=(const iterator& other) const { return node_ != other.node_; }
        };
        list() : size_(0) {
            head_ = new Node();      // 创建哨兵节点
            head_->next = head_;
            head_->prev = head_;
        }

        ~list() { clear(); delete head_; }

        inline size_t size() const { return size_; }
        inline bool empty() const { return size_ == 0; }

        inline void clear() {
            Node* curr = head_->next;
            while (curr != head_) {
                Node* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
            head_->next = head_;
            head_->prev = head_;
            size_ = 0;
        }

        inline void push_back(const T& value) {
            Node* node = new Node(value);
            Node* tail = head_->prev;
            link_nodes(tail, node);
            link_nodes(node, head_);
            ++size_;
        }

        inline void push_back(T&& value) {
            Node* node = new Node(std::move(value));
            Node* tail = head_->prev;
            link_nodes(tail, node);
            link_nodes(node, head_);
            ++size_;
        }

        inline void push_front(const T& value) {
            Node* node = new Node(value);
            Node* first = head_->next;
            link_nodes(head_, node);
            link_nodes(node, first);
            ++size_;
        }

        inline void push_front(T&& value) {
            Node* node = new Node(std::move(value));
            Node* first = head_->next;
            link_nodes(head_, node);
            link_nodes(node, first);
            ++size_;
        }

        inline void insert(size_t index, const T& value) {
            if (index > size_) throw std::out_of_range("index out of range");
            Node* curr = head_->next;
            for (size_t i = 0; i < index; ++i) curr = curr->next;
            Node* node = new Node(value);
            Node* prev = curr->prev;
            link_nodes(prev, node);
            link_nodes(node, curr);
            ++size_;
        }

        inline void insert(size_t index, T&& value) {
            if (index > size_) throw std::out_of_range("index out of range");
            Node* curr = head_->next;
            for (size_t i = 0; i < index; ++i) curr = curr->next;
            Node* node = new Node(std::move(value));
            Node* prev = curr->prev;
            link_nodes(prev, node);
            link_nodes(node, curr);
            ++size_;
        }

        inline void erase(size_t index) {
            if (index >= size_) throw std::out_of_range("index out of range");
            Node* curr = head_->next;
            for (size_t i = 0; i < index; ++i) curr = curr->next;
            Node* prev = curr->prev;
            Node* next = curr->next;
            link_nodes(prev, next);
            delete curr;
            --size_;
        }

        inline iterator begin() {
            return head_->next;
        }
        inline iterator end() {
            return head_;
        }

        inline T& at(size_t index) {
            Node* curr = head_->next;
            for (size_t i = 0; i < index; ++i) curr = curr->next;
            return curr->data;
        }

        inline const T& at(size_t index) const {
            Node* curr = head_->next;
            for (size_t i = 0; i < index; ++i) curr = curr->next;
            return curr->data;
        }

        // operator[] 索引器，不检查越界
        inline T& operator[](size_t index) { return at(index); }
        inline const T& operator[](size_t index) const { return at(index); }
    };

} // namespace fake
