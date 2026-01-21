#pragma once
#include <memory>
#include <stdexcept>
namespace fake 
{
	template<typename T>
	class vector
	{
	private:
		T* begin_;
		T* end_;
		T* cap_;
		std::allocator<T> alloc_;	
		inline void swap(vector& other) noexcept {
			std::swap(begin_, other.begin_);
			std::swap(end_, other.end_);
			std::swap(cap_, other.cap_);
		}
	public:
		using iterator = T*;
		vector() noexcept
			:begin_(nullptr), end_(nullptr), cap_(nullptr){}
		~vector() {
			clear();
			if (begin_) {
				alloc_.deallocate(begin_,capacity());
			}
		}
		vector(vector&& other) noexcept
			: begin_(other.begin_), end_(other.end_), cap_(other.cap_) {

			other.begin_ = other.end_ = other.cap_ = nullptr;
		}
		vector(const vector& other)
			: begin_(nullptr), end_(nullptr), cap_(nullptr) {

			size_t n = other.size();
			begin_ = alloc_.allocate(n);
			cap_ = begin_ + n;
			end_ = begin_;

			try {
				for (T* p = other.begin_; p != other.end_; ++p, ++end_) {
					alloc_.construct(end_, *p);
				}
			}
			catch (...) {
				clear();
				alloc_.deallocate(begin_, n);
				throw;
			}
		}
		vector& operator=(vector&& other) noexcept {
			if (this != &other) {
				clear();
				if (begin_)
					alloc_.deallocate(begin_, capacity());

				begin_ = other.begin_;
				end_ = other.end_;
				cap_ = other.cap_;

				other.begin_ = other.end_ = other.cap_ = nullptr;
			}
			return *this;
		}
		vector& operator=(vector other) {
			swap(other);
			return *this;
		}
		inline size_t size() const noexcept  
		{
			return end_ - begin_;
		}
		inline size_t capacity() const noexcept 
		{
			return cap_ - begin_;
		}
		inline void clear() noexcept {
			while (end_ != begin_) {
				alloc_.destroy(--end_);
			}
		}
		inline void reserve(size_t new_cap) {
			if (new_cap <= capacity()) return;

			T* new_mem = alloc_.allocate(new_cap);
			T* new_end = new_mem;

			try {
				for (T* p = begin_; p != end_; ++p, ++new_end) {
					alloc_.construct(new_end, std::move_if_noexcept(*p));
				}
			}
			catch (...) {
				while (new_end != new_mem)
					alloc_.destroy(--new_end);
				alloc_.deallocate(new_mem, new_cap);
				throw;
			}

			clear();
			if (begin_)
				alloc_.deallocate(begin_, capacity());

			begin_ = new_mem;
			end_ = new_end;
			cap_ = begin_ + new_cap;
		}
		inline void push_back(const T& value) {
			emplace_back(value);
		}
		inline void push_back(T&& value) {
			emplace_back(std::move(value));
		}
		inline void push_back_range(const vector<T>& other)
		{		
			size_t othe_size = other.size();
			if (othe_size == 0) return;
			size_t need_cap = othe_size + size();
			size_t my_cap = capacity();
			while (my_cap < need_cap)
			{
				my_cap = my_cap == 0 ? 1 : 2 * my_cap;
			}
			reserve(my_cap);
			for (size_t i = 0; i < othe_size; i++,end_++)
			{
				alloc_.construct(end_,other[i]);
			}
		}
		inline void push_back_range(vector<T>&& other)
		{		
			size_t othe_size = other.size();
			if (othe_size == 0) return;
			size_t need_cap = othe_size + size();
			size_t my_cap = capacity();
			while (my_cap < need_cap)
			{
				my_cap = my_cap == 0 ? 1 : 2 * my_cap;
			}
			reserve(my_cap);
			for (size_t i = 0; i < othe_size; i++,end_++)
			{
				alloc_.construct(end_,std::move(other[i]));
			}
			other.begin_ = nullptr;
			other.end_ = nullptr;
			other.cap_ = nullptr;
		}
		inline void shrink_to_fit() {
			size_t n = size();
			if (n == capacity()) return; 

			T* new_mem = alloc_.allocate(n);
			T* new_end = new_mem;

			try {
				for (T* p = begin_; p != end_; ++p, ++new_end) {
					alloc_.construct(new_end, std::move_if_noexcept(*p));
				}
			}
			catch (...) {
				while (new_end != new_mem) alloc_.destroy(--new_end);
				alloc_.deallocate(new_mem, n);
				throw;
			}

			// 清理旧内存
			clear();
			if (begin_) alloc_.deallocate(begin_, capacity());

			begin_ = new_mem;
			end_ = new_end;
			cap_ = begin_ + n;
		}
		inline void insert(size_t index, const T& value) {
			if (index > size())
				throw std::out_of_range("vector index out of range");

			// 确保有足够空间
			if (end_ == cap_)
				reserve(capacity() == 0 ? 1 : capacity() * 2);

			// 从末尾向前移动元素
			T* pos = begin_ + index;
			T* new_end = end_;
			for (T* p = end_; p != pos; --p) {
				alloc_.construct(p, std::move(*(p - 1)));
				alloc_.destroy(p - 1);
			}

			// 构造新元素
			alloc_.construct(pos, value);
			++end_;
		}
		inline iterator begin() {
			return begin_;
		}
		inline iterator end() {
			return end_;
		}
		inline T& operator[](size_t i) noexcept {
			return begin_[i];
		}
		inline T& at(size_t index) {
			if (index >= size())
			{
				throw std::out_of_range("vector index out of range");
			}
			else
			{
				return begin_[index];
			}
		}
		template <typename... Args>
		inline void emplace_back(Args&&... args) {
			if (end_ == cap_) {
				reserve(capacity() == 0 ? 1 : capacity() * 2);
			}
			std::allocator_traits<std::allocator<T>>::construct(alloc_, end_, std::forward<Args>(args)...);
			++end_;
        }
		const T& operator[](size_t i) const noexcept {
			return begin_[i];
		}
	};
}

