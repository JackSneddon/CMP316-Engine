#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "VFS.h"

namespace Defenestrate
{
	using ResourceHandle = uint32_t;

	class ResourceModule
	{
		friend class ResourceManager;
		using ResourceManRef = std::shared_ptr<ResourceModule>;
	public:
		virtual ~ResourceModule() = default;

		virtual ResourceHandle Load(const std::string& name, const std::string& filepath) = 0;
		virtual void* Get(ResourceHandle handle) = 0;
		void* Get(const std::string& name) { return Get(MakeHandle(name)); }
		std::string NameOf(ResourceHandle handle) { return handleNames[handle]; }
	protected:
		static ResourceHandle MakeHandle(const std::string& name) { static std::hash<std::string> hasher = {}; return static_cast<ResourceHandle>(hasher(name)); }

		virtual void Init(std::shared_ptr<VirtualFileSystem> _vfs) = 0;
		virtual void ShutDown() = 0;

	protected:
		std::map<ResourceHandle, std::string> handleNames;
		std::shared_ptr<VirtualFileSystem> vfs;
	};
	using ResourceManRef = std::shared_ptr<ResourceModule>;

}