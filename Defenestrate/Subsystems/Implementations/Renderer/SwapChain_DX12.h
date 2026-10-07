#pragma once
#include "Defenestrate/Subsystems/Renderer/SwapChain.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class SwapChain_DX12 final : public SwapChain
	{
		friend class FrameBuffer_DX12;
	public:
		SwapChain_DX12(const SwapChainDesc& desc);
		virtual ~SwapChain_DX12();

		virtual void Bind();
		virtual void Unbind();

		virtual void SetFrameBuffer(std::shared_ptr<FrameBuffer>& fBuf);
		virtual void SetScissor(const uint2& pos, const uint2& dim);

		virtual const SwapChainDesc GetDesc() const;

	private:
		SwapChainDesc description;
		std::unique_ptr<IDXGISwapChain3> swapchain = nullptr;
		std::shared_ptr<FrameBuffer> frameBuffer = nullptr;
	};
}