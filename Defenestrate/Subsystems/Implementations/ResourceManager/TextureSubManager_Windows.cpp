#include "TextureSubManager_Windows.h"
#include <SDL3_image/SDL_image.h>

namespace Defenestrate
{
	TextureSubManager_Window::TextureSubManager_Window()
	{
	}
	ResourceHandle TextureSubManager_Window::Load(const char* name, const wchar_t* filepath)
	{
		return ResourceHandle();
	}
	void* TextureSubManager_Window::Get(ResourceHandle handle)
	{
		return nullptr;
	}
}