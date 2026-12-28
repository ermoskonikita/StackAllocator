#pragma once
#include <new>
#include <cstddef>
#include <utility>
#include <memory>
#include <cstdint>
#include <type_traits>

template<size_t N>
class AllocatorBuffer {
	static_assert(N > 0 && N <= INT32_MAX, "Invalid buffer size");
	template <class T, size_t M> friend class StackAllocator;
private:
	alignas(std::max_align_t) std::byte buf[(N > 0 && N <= static_cast<size_t>(INT32_MAX)) ? N : 1];
	size_t offset = 0;
public:
	AllocatorBuffer() = default;
	AllocatorBuffer(const AllocatorBuffer& other) = delete;
	AllocatorBuffer& operator=(const AllocatorBuffer& other) = delete;

	void reset() noexcept {
		offset = 0;
	}

	size_t used() const noexcept {
		return offset;
	}

	size_t remaining() const noexcept {
		return N - offset;
	}
};

template <class T,size_t N>
class StackAllocator {
private:
	AllocatorBuffer<N>* buf_ptr;
public:
	using value_type = T;
	template<class U, size_t M> friend class StackAllocator;

	using propagate_on_container_copy_assignment = std::true_type;
	using propagate_on_container_move_assignment = std::true_type;
	using propagate_on_container_swap = std::true_type;

	StackAllocator(AllocatorBuffer<N>& buf_p) noexcept : buf_ptr(&buf_p) {}

	template<class U>
	StackAllocator(const StackAllocator<U, N>& other) noexcept : buf_ptr(other.buf_ptr) {}

	[[nodiscard]] T* allocate(size_t n) {
		if (n == 0) {
			return nullptr;
		}
		if (n > SIZE_MAX / sizeof(T)) {
			throw std::bad_alloc();
		}

		size_t bytes = n * sizeof(T);
		size_t space = N - buf_ptr->offset;
		void* p = buf_ptr->buf + buf_ptr->offset;
		if (!std::align(alignof(T), bytes, p, space)) {
			throw std::bad_alloc();
		}

		buf_ptr->offset = N - space + bytes;
		return static_cast<T*>(p);
	}

	void deallocate(T* p, size_t n) noexcept {
		if (p == nullptr || n == 0) return;
		if (reinterpret_cast<std::byte*>(p + n) == buf_ptr->buf + buf_ptr->offset) {
			buf_ptr->offset -= sizeof(T) * n;
		}
	}

	template<class U, class...Args>
	void construct(U* p, Args&&...args) {
		::new(static_cast<void*>(p)) U(std::forward<Args>(args)...);
	}

	template<class U>
	void destroy(U* p) noexcept {
		p->~U();
	}

	bool operator==(const StackAllocator& other) const noexcept = default;

	template <class U>
	struct rebind {
		using other = StackAllocator<U, N>;
	};
};