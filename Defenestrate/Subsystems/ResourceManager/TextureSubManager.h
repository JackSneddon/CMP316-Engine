#pragma once
#include "ResourceModule.h"
#include "Defenestrate/Subsystems/Renderer/Texture.h"
#include "Defenestrate/Memory/Pool.h"

namespace Defenestrate
{
	class TextureSubManager : public ResourceModule
	{
		friend class ResourceManager;
	public:
		virtual ~TextureSubManager() = default;

		virtual ResourceHandle Load(const std::string& name, const std::string& filepath) override = 0;
		virtual void* Get(ResourceHandle handle) override = 0;

		static std::shared_ptr<TextureSubManager> CreateManager();
	protected:
		virtual void Init(std::shared_ptr<VirtualFileSystem> _vfs) override = 0;
		virtual void ShutDown() override = 0;
	};
}