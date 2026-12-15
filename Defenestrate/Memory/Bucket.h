#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"
#include "Defenestrate/macros.h"
#include "Pool.h"
#include <typeindex>
#include <concepts>
#include "Defenestrate/Subsystems/EntityManagement/BehaviourBase.h"

namespace Defenestrate
{
	template<class T> class Bucket;//forwardDecl

	// exists solely to have containers of different bucket types
	class BucketBase{
	public: 
		virtual ~BucketBase() = default;
		virtual void ForEach(std::function<void(BehaviorBase* behaviour)>& callOn) = 0;
		virtual void Remove(const size_t& owner) = 0;
		virtual void Clear() = 0;
	};

	
	template<class T>
	struct BucketHandle
	{
		size_t owner=0;
		size_t n=0; // if an owner has more than one of the same item
		Bucket<T>* bucket = nullptr;

		inline T& operator()() 
		{
			if (bucket) return *(bucket->Get(*this));
			DFS_ERROR("Tried to dereference a handle that hasn't been filled yet: %s | %i:%i", typeid(T).name(), owner, n);
			T* t = new T();
			return *t; 
		};
		inline void Destroy() { if (bucket) bucket->Remove(*this); }
		
		explicit operator bool() const { return bucket ? bucket->Has(*this) : false; };
	};

	/// <summary>
	/// Sparse set implementation that lives on top of an object pool.
	/// </summary>
	/// <typeparam name="T">Type to store.</typeparam>
	template <class T>
	class Bucket : public BucketBase
	{
	public:
		/*class iterator {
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
		};*/
		using Handle = BucketHandle<T>;
	private:
		struct compareHandles
		{
			bool operator()(const Handle& a, const Handle& b) const
			{
				if (a.owner == b.owner)
				{
					return a.n < b.n;
				}
				return a.owner < b.owner;
			}
		};
	public:
		DEFAULT_COPY_MOVE(Bucket)
		virtual ~Bucket() = default;

		Bucket(size_t cap) : capacity(cap)
		{
			dense = Pool<T>(capacity);
		}
		Bucket() {};
	public:
		const T& operator[](const Handle& handle) const
		{
			return *Get(handle);
		}

		T& operator[](const Handle& handle)
		{
			return *Get(handle);
		}

		/// <summary>
		/// Gets the first item belonging to the given owner.
		/// </summary>
		/// <param name="owner">Owner of the item.</param>
		/// <returns>Item ptr if owner has one, otherwise nullptr.</returns>
		T* Get(const size_t& owner)
		{
			return Get(MakeHandle(owner));
		}

		/// <summary>
		/// Gets the item from the corresponding handle.
		/// </summary>
		/// <param name="handle">Handle for the item.</param>
		/// <returns>Item ptr if handle is valid, otherwise nullptr</returns>
		T* Get(const Handle& handle)
		{
			if (Has(handle))return sparse[handle];
			DFS_ERROR("Requested an entry from a bucket using an invalid handle: %s | %i:%i", typeid(T).name(), handle.owner, handle.n);
			return nullptr;
		}

		/// <summary>
		/// Checks if the bucket already contains a certain handle.
		/// </summary>
		/// <param name="h">Handle to check.</param>
		/// <returns>true if the bucket contains it.</returns>
		bool Has(Handle h)
		{
			auto it = sparse.find(h);
			return it != sparse.end() && it->second != nullptr;
			//return sparse.contains(h) && sparse[h]!=nullptr;
		}

		/// <summary>
		/// Checks if the bucket already contains an item from an owner.
		/// </summary>
		/// <param name="h">Owner to check.</param>
		/// <returns>true if the bucket contains it.</returns>
		bool Has(size_t owner)
		{
			BucketHandle handle = MakeHandle(owner);
			return Has(handle);
		}

		/// <summary>
		/// Emplaces an item into the bucket.
		/// </summary>
		/// <typeparam name="...Args">Creation args.</typeparam>
		/// <param name="owner">Owning entity.</param>
		/// <param name="...args">Creation args.</param>
		/// <returns>A handle for the item.</returns>
		template<typename... Args>
		Handle Add(const size_t& owner, Args&&... args)
		{
			BucketHandle h = MakeHandle(owner);
			h.n--;
			return Add(h, std::forward<Args>(args)...);
		}

		/// <summary>
		/// Emplaces an item into the bucket.
		/// Use this when an owner needs >1 items in the same bucket.
		/// </summary>
		/// <typeparam name="...Args">Creation args.</typeparam>
		/// <param name="previous">Handle of the previous item added by this owner.</param>
		/// <param name="...args">Creation args.</param>
		/// <returns>A handle for the item.</returns>
		template<typename... Args>
		Handle Add(Handle previous, Args&&... args)
		{
			if (dense.size() >= capacity)
			{
				DFS_ERROR("Attempted to add an item to a full bucket: %s | %i:%i", typeid(T).name(), previous.owner, previous.n);
				return previous;
			}
			previous.n++;

			T* t = dense.emplace(std::forward<Args>(args)...);
			sparse[previous] = t;

			return previous;
		}

		/// <summary>
		/// Removes an item from the bucket.
		/// Costs O(n), use sparingly.
		/// </summary>
		/// <param name="handle">handle of the item to remove.</param>
		void Remove(const Handle& handle)
		{
			//if (!Has(handle)) DFS_WARN("Attempted to remove a non-existant or already removed item from a bucket: %s | %i:%i", typeid(T).name(), handle.owner, handle.n);
			if (!Has(handle)) return;
			// before removal, find the handle of the item that will replace the removed item
			Handle oldTop;
			T* pOldTop = &(*(dense.end()--));
			for (auto& [h, ptr] : sparse)
			{ 
				if (ptr == pOldTop)
				{
					oldTop = h;
					break;
				}
			};

			// removing from the pool moves the top of the pool into the hole
			// this gets the item to remove, removes it, and gets given the ptr that filled that hole.
			T* removing = sparse[handle];
			T* oldTopNewPtr = dense.erase(removing);

			// update the ptr for the top handle
			// if the dense was of size 1, nothing was swapped. so double check handle is valid
			if(oldTop) sparse[oldTop] = oldTopNewPtr;

			// unset the old handle
			sparse.erase(handle);
			//sparse[handle] = nullptr;
		}

		/// <summary>
		/// Removes the first item of an owner from the bucket.
		/// Costs O(n), use sparingly.
		/// </summary>
		/// <param name="handle">owner of the item to remove.</param>
		void Remove(const size_t& owner) override
		{
			Handle handle = MakeHandle(owner);
			
			return Remove(handle);
		}

		/// <summary>
		/// Clears the bucket.
		/// </summary>
		virtual void Clear() override
		{
			sparse.clear();
			dense.clear();
		}

		/// <summary>
		/// For each behaviour in the bucket, passes it through the provided function.
		/// </summary>
		/// <param name="callOn">Function to pass behaviours through</param>
		virtual void ForEach(std::function<void(BehaviorBase* behaviour)>& callOn) override
		{
			for (auto& entry : sparse)
			{
				callOn(reinterpret_cast<BehaviorBase*>(entry.second));
			}
		}

		/// <summary>
		/// How many elements are in the bucket.
		/// </summary>
		/// <returns>Number of elements.</returns>
		size_t size()
		{
			return dense.size();
		}


		/*iterator begin() { return iterator(reinterpret_cast<T*>(&(*dense.begin()))); };
		iterator end() { return iterator(reinterpret_cast<T*>(&(*dense.end()))); };*/
		
		std::map<Handle, T*, compareHandles>::iterator begin() { return sparse.begin(); };
		std::map<Handle, T*, compareHandles>::iterator end() { return sparse.end(); };

	private:
		Pool<T> dense;
		std::map<Handle, T*, compareHandles> sparse;

		size_t capacity = 0;
	public:
		Handle MakeHandle(size_t s)
		{
			Handle h;
			h.owner = s;
			h.n = 1;
			h.bucket = this;
			return h;
		}
	};
}
