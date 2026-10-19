#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"
#include "Defenestrate/macros.h"

namespace Defenestrate
{

	/// <summary>
	/// A fixed size pool allocator.
	/// </summary>
	/// <typeparam name="T">Type that is stored</typeparam>
	/// <typeparam name="Capacity">Max number of entries stored</typeparam>
	template<typename T>
	class Pool
	{
	public:
		class iterator {
		public:
			iterator(T* _ptr) : ptr(_ptr)
			{

			}

			T& operator*() const { return *ptr; }
			T* operator->() const { return ptr; }
			iterator& operator++() { ++ptr; return *this; }
			iterator operator++(int) { auto t = *this; ++ptr; return t; }
			iterator& operator--() { --ptr; return *this; }
			iterator operator--(int) { auto t = *this; --ptr; return t; }
			bool operator==(const iterator& other) const { return ptr == other.ptr; }
			bool operator!=(const iterator& other) const { return ptr != other.ptr; }

			private:
			T* ptr;
		};

	public:
		Pool() : pool(nullptr), free(nullptr) {};
		Pool(size_t _capacity)
		{
			capacity = _capacity;
			pool = reinterpret_cast<T*>(malloc(sizeof(T) * capacity));
			free = pool;
		};

		~Pool()
		{
			release();	
		}

		Pool(const Pool&) = delete;
		Pool& operator=(const Pool&) = delete;

		Pool(Pool&& o) noexcept : pool(o.pool), free(o.free), capacity(o.capacity), _size(o._size)
		{
			o.pool = o.free = nullptr;
			o.capacity = o._size = 0;
		}

		Pool& operator=(Pool&& o) noexcept
		{
			if (this != &o)
			{
				release();
				pool = o.pool; free = o.free;
				capacity = o.capacity; _size = o._size;
				o.pool = o.free = nullptr;
				o.capacity = o._size = 0;
			}
			return *this;
		}

		//const T* operator[](const int i) const { return pool + i; }//get
		//T* operator[](const int i) { return pool + i; }//set
	public:

	/// <summary>
	/// Creates a new entry and places it in the pool.
	/// </summary>
	/// <param name="...args">arguments to create new.</param>
	/// <returns>ptr to new entry in the pool.</returns>
	template <typename... Args>
	T* emplace(Args&&... args)
	{
		if (_size == capacity)
		{
			DFS_ERROR("Attempted to add a member to a full pool.");
			return nullptr;
		}

		T* chunk = free;
		free = chunk + 1;
		new(chunk) T(std::forward<Args>(args)...);
		_size++;
		return reinterpret_cast<T*>(chunk);
	}

	/// <summary>
	/// Create a copy and place new entry in the pool.
	/// </summary>
	/// <param name="t">Original.</param>
	/// <returns>ptr to new entry in the pool.</returns>
	T* push(const T& t)
	{
		return emplace(t);
	}

	/// <summary>
	/// Removes an entry from the pool.
	/// Fills its gap with the top entry in the pool.
	/// The ptr passed in stays alive since new data lives there now.
	/// </summary>
	/// <param name="t">ptr to the entry to delete.</param>
	/// <returns>old ptr for the entry that filled the gap.</returns>
	T* erase(T* t)
	{
		T* dest = t;
		T* source = free - 1;

		(*t).~T();
		if (dest != source)
		{
			T* src = reinterpret_cast<T*>(source);
			new(dest) T(std::move(*src));
			(*src).~T();
		}

		free = source;
		_size--;

		return source;
	}

	/// <summary>
	/// Resets the free head. Doesn't actually destroy any data.
	/// </summary>
	void clear()
	{
		for (T& c : *this)
		{
			c.~T();
		}
		free = pool;
		_size = 0;
	}

	size_t size() { return _size; }
	T* data() { return reinterpret_cast<T*>(pool); }

	iterator begin() { return iterator(reinterpret_cast<T*>(pool)); }
	iterator end() { return iterator(reinterpret_cast<T*>(free)); }

	private:
	void release()
	{
		for (T* p = pool; p != free; ++p) p->~T();
		std::free(pool);
		pool = free = nullptr;
		capacity = _size = 0;
	}

	private:
	T* pool=nullptr;
	T* free=nullptr;
	size_t capacity = 0;
	size_t _size = 0;
	};
}