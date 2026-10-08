#include "RenderTexture_DX12.h"
#include "GraphicsContext_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"

namespace Defenestrate
{
	RenderTexture_DX12::RenderTexture_DX12(const RenderTextureDesc& desc)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		HRESULT hr;

		D3D12_RESOURCE_DESC texDesc = {};
		texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		texDesc.Alignment = 0;
		texDesc.Width = desc.dimensions.x;
		texDesc.Height = desc.dimensions.y;
		texDesc.DepthOrArraySize = 1;
		texDesc.MipLevels = desc.mips;
		texDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		texDesc.SampleDesc.Count = desc.samples;
		texDesc.SampleDesc.Quality = 0;
		texDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		texDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

		D3D12_HEAP_PROPERTIES heapProp = {};
		heapProp.Type = D3D12_HEAP_TYPE_DEFAULT;

		ID3D12Resource* offscreenTarget = nullptr;
		hr = device.lock()->CreateCommittedResource(
			&heapProp,
			D3D12_HEAP_FLAG_NONE,
			&texDesc,
			D3D12_RESOURCE_STATE_RENDER_TARGET,
			nullptr,
			IID_PPV_ARGS(&offscreenTarget)
		);
		DFS_ASSERT(SUCCEEDED(hr));

		D3D12_RENDER_TARGET_VIEW_DESC rtvDesc = {};
		rtvDesc.Format = texDesc.Format;
		rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

		device.lock()->CreateRenderTargetView(offscreenTarget, &rtvDesc, rtvCpuHandle);

	}
	RenderTexture_DX12::~RenderTexture_DX12()
	{
	}

	void RenderTexture_DX12::Clear(const float4& colour)
	{

	}

	void RenderTexture_DX12::CopyToSwapChain(std::shared_ptr<SwapChain> swap, const uint2& topLeftBottomRight)
	{
	}
}