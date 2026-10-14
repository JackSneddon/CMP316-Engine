#include "Texture.h"
#include "RendererBackend.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/Texture_DX12.h"
namespace Defenestrate
{
	TextureRef Texture::CreateTexture(const TextureDescription& desc)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_shared<Texture_DX12>(desc);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a texture with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}