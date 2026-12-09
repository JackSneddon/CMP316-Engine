#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "ResourceModule.h"
#include "VFS.h"
#include <concepts>
#include <typeindex>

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
		ResourceHandle Load(const char* name, const char* filepath)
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
		T* Get(const char* name)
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
		const char* NameOf(ResourceHandle handle)
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Name fetch failed. No resource manager found for resource: %s", typeid(T).name());
				return "ERROR";
			}

			return it->second->NameOf(handle);
		}

		template<typename T>
		std::vector<std::pair<ResourceHandle, const char*>> GetAllHandlesWithNames()
		{
			auto it = subManagers.find(std::type_index(typeid(T)));

			if (it == subManagers.end())
			{
				DFS_ERROR("Failed to fetch all handles with names. No resource manager found for resource: %s", typeid(T).name());
				return {};
			}
			
			return std::vector<std::pair<ResourceHandle, const char*>>(it->second->handleNames.begin(), it->second->handleNames.end());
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
