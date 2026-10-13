#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "ResourceModule.h"
#include <concepts>
#include <typeindex>

namespace Defenestrate
{
	class ResourceManager
	{
		friend class Core;
	protected:
		ResourceManager() = default;
		~ResourceManager() = default;

		void Init();
	public:
		/// <summary>
		/// Registers a sub-manager that manages a specific resource.
		/// </summary>
		/// <typeparam name="M">The type of the manager being registered.</typeparam>
		/// <typeparam name="R">The type of the resource the registered sub-manager manages.</typeparam>
		/// <param name="subman">Shared ptr to the sub-manager being registered.</param>
		template<typename M, typename R> requires std::derived_from<M, ResourceModule>
		void RegisterSubManager(std::shared_ptr<M> subman)
		{
			subManagers[std::type_index(typeid(R))] = M;
		}

		/// <summary>
		/// Loads a resource into a sub-manager;
		/// </summary>
		/// <typeparam name="T">The type of the resource.</typeparam>
		/// <param name="name">What to call this object.</param>
		/// <param name="filepath">Path from working directory to file.</param>
		/// <returns>A handle to request the resource with.</returns>
		template <typename T>
		ResourceHandle Load(const char* name, const wchar_t* filepath)
		{
			auto it = subManagers.find(std::type_index(typeid(T)));
			static_assert(it != subManagers.end(), "The requested resource does not have an associated sub manager");
			if (it == subManagers.end()) return nullptr;

			return it->second->Load(name, filepath);
		}
		
		/// <summary>
		/// Gets a ptr to the requested resource.
		/// </summary>
		/// <typeparam name="T">The type of the resource.</typeparam>
		/// <param name="handle">The handle for this resource.</param>
		/// <returns>Ptr to a resource.</returns>
		template<typename T>
		T* Get(ResourceHandle handle)
		{
			auto it = subManagers.find(std::type_index(typeid(T)));
			static_assert(it != subManagers.end(), "The requested resource does not have an associated sub manager");
			if (it == subManagers.end()) return nullptr;

			return (T*)it->second->Get(handle);
		}

		/// <summary>
		/// Gets a ptr to the requested resource.
		/// </summary>
		/// <typeparam name="T">The type of the resource.</typeparam>
		/// <param name="name">The name of this resource.</param>
		/// <returns>Ptr to a resource.</returns>
		template<typename T>
		T* Get(const char* name)
		{
			return Get(ResourceModule::MakeHandle("name"));
		}

	private:
		std::map<std::type_index, ResourceManRef> subManagers;
	};
}
