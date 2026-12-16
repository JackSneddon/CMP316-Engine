#pragma once
#include "ResourceModule.h"
#include "Defenestrate/Memory/Pool.h"
#include "Defenestrate/Subsystems/Renderer/Pipeline.h"

namespace Defenestrate
{
	class ShaderBlobSubManager : public ResourceModule
	{
		friend class ResourceManager;
	public:
		ShaderBlobSubManager() = default;
		virtual ~ShaderBlobSubManager() = default;

	public:
		virtual ResourceHandle Load(const std::string& name, const std::string& filepath) final;
		virtual void* Get(ResourceHandle handle) final;
	protected:

		virtual void Init(std::shared_ptr<VirtualFileSystem> _vfs) final;
		virtual void ShutDown() final;

	private:
		std::map<ResourceHandle, ShaderBlob> registry;
	};
}