#include "SwapChain_DX12.h"
#include "FrameBuffer_DX12.h"
#include "GraphicsContext_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"

namespace Defenestrate
{
	SwapChain_DX12::SwapChain_DX12(const SwapChainDesc& desc)
	{
		description = desc;
		HRESULT hr;

		auto ctx = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock();

		DXGI_SWAP_CHAIN_DESC scDesc{};
		scDesc.BufferCount = description.bufferCount;
		scDesc.BufferDesc.Width = description.dimensions.x;
		scDesc.BufferDesc.Height = description.dimensions.y;
		scDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
		scDesc.OutputWindow = (HWND)description.rawWindowHandle;
		scDesc.SampleDesc.Count =1 ;
		scDesc.Windowed = TRUE;
		scDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;

		IDXGISwapChain* tmpSC = nullptr;
		hr = ctx->GetFactory()->CreateSwapChain(ctx->GetCommandQueue().Get(), &scDesc, &tmpSC);
		DFS_ASSERT(SUCCEEDED(hr));
		IDXGISwapChain3* swapChain = nullptr;
		hr = tmpSC->QueryInterface(IID_PPV_ARGS(&swapChain));
		DFS_ASSERT(SUCCEEDED(hr));
		tmpSC->Release();
		tmpSC = nullptr;
		swapchain.Attach(swapChain);

		SetScissor({ 0,0 }, description.dimensions);
	}

	SwapChain_DX12::~SwapChain_DX12()
	{
		
	}

	// doesn't actually bind the swapchain to the pipeline, since you don't do that, but usage stays consistent with other rendering resources this way
	void SwapChain_DX12::Bind()
	{
		frameBuffer->SetCurrentIndex(swapchain->GetCurrentBackBufferIndex());

		D3D12_RESOURCE_BARRIER barrier = {};
		barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		barrier.Transition.pResource = frameBuffer->GetCurrentBackBuffer();
		barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
		barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
		barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

		auto cmdList = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList();
		cmdList->ResourceBarrier(1, &barrier);
		cmdList->RSSetViewports(1, &viewport);
		cmdList->RSSetScissorRects(1, &scissor);


		frameBuffer->Bind();
	}

	void SwapChain_DX12::Unbind()
	{
		frameBuffer->SetCurrentIndex(swapchain->GetCurrentBackBufferIndex());

		D3D12_RESOURCE_BARRIER barrier = {};
		barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		barrier.Transition.pResource = frameBuffer->GetCurrentBackBuffer();
		barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
		barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
		barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
		RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList()->ResourceBarrier(1, &barrier);

		frameBuffer->Unbind();
	}

	void SwapChain_DX12::Clear(const float4& colour)
	{
		frameBuffer->Clear(colour);
	}


	void SwapChain_DX12::Present()
	{
		swapchain->Present(0, DXGI_PRESENT_ALLOW_TEARING);
	}

	void SwapChain_DX12::SetFrameBuffer(FrameBufferRef& fBuf)
	{
		frameBuffer = std::reinterpret_pointer_cast<FrameBuffer_DX12>(fBuf);
	}

	void SwapChain_DX12::SetScissor(const uint2& pos, const uint2& dim)
	{
		float2 fPos = pos;
		float2 fDim = dim;
		viewport = { fPos.x, fPos.y, fDim.x, fDim.y, 0.f, 1.f };
		scissor = { static_cast<long>(pos.x),static_cast<long>(pos.y),static_cast<long>(pos.x+dim.x),static_cast<long>(pos.y+dim.y) };
		box = { pos.x, pos.y, 0, pos.x + dim.x, pos.y + dim.y, 1 };
	}

	ID3D12Resource* SwapChain_DX12::GetCurrentBackBuffer()
	{
		frameBuffer->SetCurrentIndex(swapchain->GetCurrentBackBufferIndex());
		return frameBuffer->GetCurrentBackBuffer();
	}

	D3D12_BOX* SwapChain_DX12::GetBox()
	{
		RECT r = {};
		GetWindowRect((HWND)description.rawWindowHandle, &r);
		SetScissor({ r.left, r.top }, description.dimensions);

		return &box;
	}

	RECT SwapChain_DX12::GetRect()
	{
		HWND h = (HWND)description.rawWindowHandle;
		RECT cr = {};
		GetClientRect(h, &cr);
		POINT tl = { 0, 0 };
		ClientToScreen(h, &tl);
		return { tl.x, tl.y, tl.x + cr.right, tl.y + cr.bottom };
	}

	const SwapChainDesc SwapChain_DX12::GetDesc() const
	{
		return description;
	}
}