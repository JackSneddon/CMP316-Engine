#pragma once
#include "Defenestrate/types.h"
#include "SwapChain.h"

namespace Defenestrate
{
	struct RenderTextureDesc
	{
		uint2 dimensions;
		int samples;
		int mips;

	};

	class RenderTexture
	{
	public:
		~RenderTexture() = default;

		virtual void Clear(const float4& colour) = 0;
		virtual void CopyToSwapChain(std::shared_ptr<SwapChain> swap, const uint2& topLeftBottomRight) = 0;

		static std::shared_ptr<RenderTexture> CreateRenderTextre(const RenderTextureDesc& desc);
	};
}