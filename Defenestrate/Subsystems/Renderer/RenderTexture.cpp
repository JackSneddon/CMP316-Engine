#include "RenderTexture.h"
#include "RendererBackend.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/RenderTexture_DX12.h"

namespace Defenestrate
{
	std::shared_ptr<RenderTexture> RenderTexture::CreateRenderTextre(const RenderTextureDesc& desc)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<RenderTexture_DX12>(desc);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a render texture with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}