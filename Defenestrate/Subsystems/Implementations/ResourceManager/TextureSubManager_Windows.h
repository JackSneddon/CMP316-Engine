#pragma once
#include "Defenestrate/Subsystems/ResourceManager/TextureSubManager.h"

namespace Defenestrate
{
	class TextureSubManager_Window final : public TextureSubManager
	{
	public:
		TextureSubManager_Window();

		virtual ResourceHandle Load(const char* name, const char* filepath) override final;
		virtual void* Get(ResourceHandle handle) override final;

	private:
		DataFormat SDLFormatToDFS(uint32_t sdl);
	};
}