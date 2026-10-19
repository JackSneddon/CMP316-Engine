#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"

namespace Defenestrate
{
	using ResourceHandle = uint32_t;

	class ResourceModule
	{
		friend class ResourceManager;
		using ResourceManRef = std::shared_ptr<ResourceModule>;
	public:
		virtual ~ResourceModule() = default;

		virtual ResourceHandle Load(const char* name, const char* filepath) = 0;
		virtual void* Get(ResourceHandle handle) = 0;
		void* Get(const char* name) { return Get(MakeHandle(name)); }
	protected:
		static ResourceHandle MakeHandle(const char* name) { static std::hash<const char*> hasher = {}; return static_cast<ResourceHandle>(hasher(name)); }

		virtual void Init() = 0;
		virtual void ShutDown() = 0;
	};
	using ResourceManRef = std::shared_ptr<ResourceModule>;

}