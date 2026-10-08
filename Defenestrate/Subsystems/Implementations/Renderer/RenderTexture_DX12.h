#include "Defenestrate/Subsystems/Renderer/RenderTexture.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class RenderTexture_DX12 final : public RenderTexture
	{
	public:
		RenderTexture_DX12(const RenderTextureDesc& desc);
		virtual ~RenderTexture_DX12();

		virtual void Clear(const float4& colour);
		virtual void CopyToSwapChain(std::shared_ptr<SwapChain> swap, const uint2& topLeftBottomRight);
	};
}