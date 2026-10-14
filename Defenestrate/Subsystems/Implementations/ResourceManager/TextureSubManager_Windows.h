#pragma once
#include "Defenestrate/Subsystems/ResourceManager/TextureSubManager.h"

namespace Defenestrate
{
	class TextureSubManager_Window final : public TextureSubManager
	{
	public:
		TextureSubManager_Window();

		virtual ResourceHandle Load(const char* name, const wchar_t* filepath) override final;
		virtual void* Get(ResourceHandle handle) override final;
	};
}