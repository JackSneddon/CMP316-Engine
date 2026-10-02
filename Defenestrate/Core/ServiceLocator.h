#include "Defenestrate/macros.h"
#include <map>
#include <typeinfo>
#include <memory>

namespace Defenestrate
{
	class ServiceLocator
	{
	private:
		ServiceLocator() {}; // only the server can make itself
		DISABLE_COPY_MOVE(ServiceLocator)

		ServiceLocator& instance() // only the server can get itself
		{
			static std::unique_ptr<ServiceLocator> singleton(new ServiceLocator());
			return *singleton;
		}

	public:
		
		template <typename T>
		///<summary>
		/// The locator creates a shared ptr for the desired service
		/// The locator owns the service
		///</summary>
		static std::shared_ptr<T> Register();

		template <typename T>
		///<summary>
		/// Retrieves the desired service from the locator.
		/// (This can be a null version of the service with no/dummy implementation)
		///</summary>
		static std::shared_ptr<T> Get();
	private:
		std::map<size_t, void*> services;
	};
}