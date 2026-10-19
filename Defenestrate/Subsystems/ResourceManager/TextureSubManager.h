#pragma once
#include "ResourceModule.h"
#include "Defenestrate/Subsystems/Renderer/Texture.h"

namespace Defenestrate
{
	class TextureSubManager : public ResourceModule
	{
		friend class ResourceManager;
	public:
		virtual ~TextureSubManager() = default;

		virtual ResourceHandle Load(const char* name, const char* filepath) override = 0;
		virtual void* Get(ResourceHandle handle) override = 0;

		static std::shared_ptr<TextureSubManager> CreateManager();
	protected:
		virtual void Init() override = 0;
		virtual void ShutDown() override = 0;

	protected:
		std::map<ResourceHandle, TextureRef> registry;
	};
}