#pragma once
#include "Defenestrate/Subsystems/Renderer/Texture.h"

namespace Defenestrate
{
	class Texture_DX12 final : public Texture
	{
	public:
		Texture_DX12(const TextureDescription& desc);
		virtual ~Texture_DX12();
	protected:
	};
}