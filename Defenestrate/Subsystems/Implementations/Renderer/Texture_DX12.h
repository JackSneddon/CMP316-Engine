#pragma once
#include "Defenestrate/Subsystems/Renderer/Texture.h"
#include <SDL3_image/SDL_image.h>

namespace Defenestrate
{
	class Texture_DX12 final : public Texture
	{
	public:
		Texture_DX12(const TextureDescription& desc);
		virtual ~Texture_DX12();
	protected:
		SDL_Surface* sdlSurface;
	};
}