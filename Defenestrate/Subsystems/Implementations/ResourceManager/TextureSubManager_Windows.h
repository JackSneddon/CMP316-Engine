#pragma once
#include "Defenestrate/Subsystems/ResourceManager/TextureSubManager.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/Texture_DX12.h"

namespace Defenestrate
{
	class TextureSubManager_Windows final : public TextureSubManager
	{
	public:
		TextureSubManager_Windows();

		virtual ResourceHandle Load(const std::string& name, const std::string& filepath) override final;
		virtual void* Get(ResourceHandle handle) override final;

	private:
		virtual void Init(std::shared_ptr<VirtualFileSystem> _vfs) override final;
		virtual void ShutDown() override final;
	private:
		DataFormat SDLFormatToDFS(uint32_t sdl);

		Pool<Texture_DX12> dense;
		std::map<ResourceHandle, Texture_DX12*> registry;
	};
}