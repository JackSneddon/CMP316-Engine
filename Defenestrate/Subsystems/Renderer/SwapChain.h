#pragma once
#include "Defenestrate/types.h"
#include "Defenestrate/Platform/Platform.h"
#include "FrameBuffer.h"

namespace Defenestrate
{
	struct SwapChainDesc
	{
		SwapChainDesc() = default;

		unsigned int bufferCount;
		uint2 dimensions;
		WindowHandle windowHandle;
		void* rawWindowHandle;
	};

	class SwapChain
	{
		using SwapChainRef = std::shared_ptr<SwapChain>;
	public:
		virtual ~SwapChain() = default;

		virtual void Bind() = 0;
		virtual void Unbind() = 0;

		virtual void Clear(const float4& colour) = 0;
		virtual void Present() = 0;

		virtual void SetFrameBuffer(FrameBufferRef& fBuf) = 0;
		virtual void SetScissor(const uint2& pos, const uint2& dim) = 0;

		virtual const SwapChainDesc GetDesc() const = 0;

		static SwapChainRef CreateSwapChain(const SwapChainDesc& desc);
	};
	using SwapChainRef = std::shared_ptr<SwapChain>;
}