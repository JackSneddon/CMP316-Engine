#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "ResourceModule.h"
#include "VFS.h"
#include <concepts>
#include <typeindex>
#include <algorithm>

#ifndef DFS_RESOURCE_MAN
#define DFS_RESOURCE_MAN Defenestrate::Core::serviceLocator.Get<Defenestrate::ResourceManager>()
#endif // !RESOURCE_MAN


namespace Defenestrate
{
	class ResourceManager
	{
		friend class Core;
	public:
		~ResourceManager() = default;
		ResourceManager() = default;
	protected:
		void Init();
		void ShutDown();
	public:
		/// <summary>
		/// Mount a SHARD (Simple Here And Ready Data) file for the virtual file system.
		/// </summary>
		/// <param name="SHARDPath">Path to the shard.</param>
		void MountSHARD(const std::string& SHARDPath);

		/// <summary>
		/// Registers a sub-manager that manages a specific resource.
		/// </summary>
		/// <typeparam name="M">The type of the manager being registered.</typeparam>
		/// <typeparam name="R">The type of the resource the registered sub-manager manages.</typeparam>
		/// <param name="subman">Shared ptr to the sub-manager being registered.</param>
		template<typename M, typename R> requires std::derived_from<M, ResourceModule>
		void RegisterSubManager(std::shared_ptr<M> subman)
		{
			subManagers[std::type_index(typeid(R))] = std::reinterpret_pointer_cast<ResourceModule>(subman);
			subman->Init(vfs);
		}

		/// <summary>
		/// Loads a resource into a sub-manager;
		/// </summary>
		/// <typeparam name="T">The type of the resource.</typeparam>
		/// <param name="name">What to call this object.</param>
		/// <param name="filepath">Path from working directory to file.</param>
		/// <returns>A handle to request the resource with.</returns>
		template <typename T>
		ResourceHandle Load(const std::string& name, const std::string& filepath)
		{
			auto it = subManagers.find(std::type_index(typeid(T)));
			if (it == subManagers.end())
			{
				Defenestrate::LogOutput(LogLevelError, "Resource creation failed. No resource manager found for resource: %s", typeid(T).name());;
				return 0u;
			}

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
			
			if (it == subManagers.end())
			{
				DFS_ERROR("Resource fetch failed. No resource manager found for resource: %s", typeid(T).name());
				return 0u;
			}

			return (T*)it->second->Get(handle);
		}

		/// <summary>
		/// Gets a ptr to the requested resource.
		/// </summary>
		/// <typeparam name="T">The type of the resource.</typeparam>
		/// <param name="name">The name of this resource.</param>
		/// <returns>Ptr to a resource.</returns>
		template<typename T>
		T* Get(const std::string& name)
		{
			return Get<T>(ResourceModule::MakeHandle(name));
		}

		/// <summary>
		/// Gets the name for the given handles.
		/// </summary>
		/// <typeparam name="T">What type is this handle for.</typeparam>
		/// <param name="handle">Handle.</param>
		/// <returns>String name of handle.</returns>
		template<typename T>
		std::string NameOf(ResourceHandle handle)
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Name fetch failed. No resource manager found for resource: %s", typeid(T).name());
				return "ERROR";
			}

			return it->second->NameOf(handle);
		}

		/// <summary>
		/// Gets the handle for a given name.
		/// </summary>
		/// <typeparam name="T">Resource the handle relates to.</typeparam>
		/// <param name="name">Name of resource.</param>
		/// <returns>Handle to resource.</returns>
		template<typename T>
		ResourceHandle HandleOf(const std::string& name)
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Handle fetch failed. No resource manager found for resource: %s", typeid(T).name());
				return {};
			}

			ResourceHandle handle = ResourceModule::MakeHandle(name);

			if (!it->second->handleNames.contains(handle))
			{
				DFS_ERROR("Tried to fetch a handle by name, but not handle under than name exists! Resource manager %s.", typeid(T).name());
				return{};
			}

			return handle;
		}

		/// <summary>
		/// Gets a vector of pairs from handle to names.
		/// </summary>
		/// <typeparam name="T">Resource handles relate to</typeparam>
		/// <returns>Vector of pairs</returns>
		template<typename T>
		std::vector<std::pair<ResourceHandle, std::string>> GetAllHandlesWithNames()
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Failed to fetch all handles with names. No resource manager found for resource: %s", typeid(T).name());
				return {};
			}
			
			return std::vector<std::pair<ResourceHandle, std::string>>(it->second->handleNames.begin(), it->second->handleNames.end());
		}

		/// <summary>
		/// Gets the handle - name map from a resource sub manager.
		/// </summary>
		/// <typeparam name="T">Resource handles relate to.</typeparam>
		/// <returns>Map.</returns>
		template<typename T>
		std::map<ResourceHandle, std::string> GetHandleNameMap()
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Failed to fetch handle name map. No resource manager found for resource: %s", typeid(T).name());
				return {};
			}

			return it->second->handleNames;
		}

		/// <summary>
		/// Gets all the handles from a sub manager as a vector.
		/// </summary>
		/// <typeparam name="T">Resource handles relate to.</typeparam>
		/// <returns>Vector of resource handles.</returns>
		template<typename T>
		std::vector<ResourceHandle> GetHandles()
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Failed to fetch handle name map. No resource manager found for resource: %s", typeid(T).name());
				return {};
			}

			std::vector<ResourceHandle> handles;
			std::transform(it->second->handleNames.begin().it->second->handleNames.end(), std::back_inserter(handles), [](const std::pair<ResourceHandle, std::string>& pair) {return pair.first; });
			return handles;
		}

		/// <summary>
		/// Gets the names of all the resources in a sub manager.
		/// </summary>
		/// <typeparam name="T">Resource the names relate to.</typeparam>
		/// <returns>Vector of cstrings.</returns>
		template<typename T>
		std::vector<std::string> GetNames()
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Failed to fetch handle name map. No resource manager found for resource: %s", typeid(T).name());
				return {};
			}

			std::vector<std::string> handles;
			std::transform(it->second->handleNames.begin().it->second->handleNames.end(), std::back_inserter(handles), [](const std::pair<ResourceHandle, std::string>& pair) {return pair.second; });
			return handles;
		}

		/// <summary>
		/// Gets the names of all the resources in a sub manager as strings.
		/// </summary>
		/// <typeparam name="T">Resource the names relate to.</typeparam>
		/// <returns>Vector of strings.</returns>
		template<typename T>
		std::vector<std::string> GetNamesString()
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Failed to fetch handle name map. No resource manager found for resource: %s", typeid(T).name());
				return {};
			}

			std::vector<std::string> handles;
			std::transform(it->second->handleNames.begin(), it->second->handleNames.end(), std::back_inserter(handles), [](const std::pair<ResourceHandle, std::string>& pair) {return std::string(pair.second); });
			return handles;
		}

		/// <summary>
		/// Gets the virtual file system the resource manager uses.
		/// </summary>
		/// <returns>Shared ptr</returns>
		std::shared_ptr<VirtualFileSystem> GetVFS() { return vfs; }

	private:
		std::map<std::type_index, ResourceManRef> subManagers;
		std::shared_ptr<VirtualFileSystem> vfs;
	};
}