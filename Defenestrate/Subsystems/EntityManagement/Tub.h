#pragma once
#include "Defenestrate/Memory/Bucket.h"

namespace Defenestrate
{
	/// <summary>
	/// Utility class for holding and accessing multiple buckets of different types.
	/// </summary>
	class Tub
	{
	public:
		Tub() = default;
		~Tub() = default;
		DEFAULT_COPY_MOVE(Tub);

	public:

		/// <summary>
		/// Makes and registers a new bucket.
		/// Generally, try make buckets here rather than passing in pre-constructed buckets.
		/// </summary>
		/// <typeparam name="T">Type stored by bucket.</typeparam>
		/// <param name="...args">Buck construction args.</param>
		/// <returns>Ptr to the bucket.</returns>
		template<typename T, typename... Args>
		Bucket<T>& MakeBucket(Args&&... args)
		{
			buckets[std::type_index(typeid(T))] = std::make_unique<Bucket<T>>(std::forward<Args>(args)...);
			return *reinterpret_cast<Bucket<T>*>(buckets[std::type_index(typeid(T))].get());
		}

		/// <summary>
		/// Get a bucket based on type.
		/// </summary>
		/// <typeparam name="T">Type stored by bucket.</typeparam>
		/// <returns>Reference to a bucket.</returns>
		template<typename T>
		Bucket<T>& GetBucket()
		{
			if (!buckets.contains(std::type_index(typeid(T))))
			{
				DFS_ERROR("Requested a non-existant bucket from tub. Bucket: %s", typeid(T).name());
				Bucket<T> t(1);
				return t;
			}

			return *reinterpret_cast<Bucket<T>*>(buckets[std::type_index(typeid(T))].get());
		}

		/// <summary>
		/// The size of the tub in buckets.
		/// </summary>
		/// <returns>No. buckets.</returns>
		size_t Size()
		{
			return buckets.size();
		}

		/// <summary>
		/// Clears all the buckets in this tub without removing the buckets.
		/// </summary>
		void EmptyBuckets()
		{
			for (auto& [id, bucket] : buckets)
			{
				bucket->Clear();
			}
		}

		std::map<std::type_index, std::unique_ptr<BucketBase>>::iterator begin() { return buckets.begin(); };
		std::map<std::type_index, std::unique_ptr<BucketBase>>::iterator end() { return buckets.end(); };

	private:
		std::map<std::type_index, std::unique_ptr<BucketBase>> buckets;
	};
}