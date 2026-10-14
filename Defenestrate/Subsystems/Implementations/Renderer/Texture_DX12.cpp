#include "Texture_DX12.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	Texture_DX12::Texture_DX12(const TextureDescription& desc)
	{
		sdlSurface = (SDL_Surface*)desc.rawTexture;

		D3D12_SUBRESOURCE_FOOTPRINT pitchedDesc = {  };
		pitchedDesc.Format = (DXGI_FORMAT)desc.format;
		pitchedDesc.Width = desc.dimensions.x;
		pitchedDesc.Height = desc.dimensions.y;
		pitchedDesc.Depth = desc.depth;
		pitchedDesc.RowPitch = desc.pitch;

		Suballocate
	}

	Texture_DX12::~Texture_DX12()
	{
		SDL_DestroySurface(sdlSurface); sdlSurface = nullptr;
	}
}