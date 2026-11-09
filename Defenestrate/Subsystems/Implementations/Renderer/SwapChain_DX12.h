#pragma once
#include "Defenestrate/Subsystems/Renderer/SwapChain.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>

using Microsoft::WRL::ComPtr;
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

		virtual void Clear(const float4& colour);
		virtual void Present() final override;

		virtual void SetFrameBuffer(FrameBufferRef& fBuf);
		virtual void SetScissor(const uint2& pos, const uint2& dim);

		ID3D12Resource* GetCurrentBackBuffer();
		D3D12_BOX* GetBox();
		RECT GetRect();

		virtual const SwapChainDesc GetDesc() const;

	private:
		SwapChainDesc description;
		ComPtr<IDXGISwapChain3> swapchain = nullptr;
		std::shared_ptr<FrameBuffer_DX12> frameBuffer = nullptr;

		D3D12_VIEWPORT viewport;
		D3D12_RECT scissor;
		D3D12_BOX box;
	};
}