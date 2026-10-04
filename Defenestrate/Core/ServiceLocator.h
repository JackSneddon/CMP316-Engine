#include "Defenestrate/macros.h"
#include "Defenestrate/common.h"
#include "Defenestrate/Core/Asserts.h"
#include <typeindex>


namespace Defenestrate
{
	class ServiceLocator
	{
		friend class Core;
	public:
		ServiceLocator() = default;
		DISABLE_COPY_MOVE(ServiceLocator)
		~ServiceLocator() = default;

		///<summary>
		/// The locator recieves an already initialised service and is ready to provide it
		///</summary>
		template <typename T>
		void Register(std::shared_ptr<T>& service)
		{
			registry[std::type_index(typeid(T))] = service;
		}

		
		///<summary>
		/// Retrieves the desired service from the locator.
		/// (This can be a null version of the service with no/dummy implementation)
		///</summary>
		template <typename T>
		std::shared_ptr<T> Get()
		{
			auto it = registry.find(std::type_index(typeid(T)));
			DFS_ASSERT_MSG(it != registry.end(), "User requested a service that is not registered.");
			if (it == registry.end()) return nullptr;
			return std::static_pointer_cast<T>(it->second);
		}

	private:

		/// <summary>
		/// Flushes all services from the registry.
		/// Generally called on engine shutdown.
		/// </summary>
		void Clear()
		{
			registry.clear();
		}
	private:
		std::map<std::type_index, std::shared_ptr<void>> registry;
	};
}