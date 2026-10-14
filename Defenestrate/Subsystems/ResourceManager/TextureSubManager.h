#pragma once
#include "ResourceModule.h"
#include "Defenestrate/Subsystems/Renderer/Texture.h"

namespace Defenestrate
{
	class TextureSubManager : public ResourceModule
	{
	public:
		virtual ~TextureSubManager() = default;

		virtual ResourceHandle Load(const char* name, const wchar_t* filepath) override = 0;
		virtual void* Get(ResourceHandle handle) override = 0;

	protected:
		std::map<ResourceHandle, TextureRef> registry;
	};
}