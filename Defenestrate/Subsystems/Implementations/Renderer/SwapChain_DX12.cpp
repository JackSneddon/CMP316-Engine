#include "SwapChain_DX12.h"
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
		scDesc.SampleDesc.Count = 1;
		scDesc.Windowed = TRUE;

		IDXGISwapChain* tmpSC = nullptr;
		hr = ctx->GetFactory().lock()->CreateSwapChain(ctx->GetCommandQueue().lock().get(), &scDesc, &tmpSC);
		IDXGISwapChain3* swapChain = nullptr;
		hr = tmpSC->QueryInterface(IID_PPV_ARGS(&swapChain));
		tmpSC->Release();
		tmpSC = nullptr;
		swapchain.reset(swapChain);
	}

	SwapChain_DX12::~SwapChain_DX12()
	{
	}

	void SwapChain_DX12::Bind()
	{

	}

	void SwapChain_DX12::Unbind()
	{

	}

	void SwapChain_DX12::SetFrameBuffer(std::shared_ptr<FrameBuffer>& fBuf)
	{
		frameBuffer = fBuf;
	}

	void SwapChain_DX12::SetScissor(const uint2& pos, const uint2& dim)
	{
	}

	const SwapChainDesc SwapChain_DX12::GetDesc() const
	{
		return description;
	}
}