#include "FrameBuffer_DX12.h"
#include "GraphicsContext_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"
#include "SwapChain_DX12.h"

namespace Defenestrate
{
	FrameBuffer_DX12::FrameBuffer_DX12(const FrameBufferSpec& spec)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		HRESULT hr;
		this->spec = spec;
		dim = spec.dimensions;

		// create descriptor heap
		D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
		rtvHeapDesc.NumDescriptors = spec.sampleCount;
		rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;

		ID3D12DescriptorHeap* _rtvHeap = nullptr;
		hr = device.lock()->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&_rtvHeap));
		DFS_ASSERT(SUCCEEDED(hr));
		rtvHeap.reset(_rtvHeap);

		renderTargets.resize(spec.sampleCount);
		incrSize = device.lock()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);;
	}

	FrameBuffer_DX12::~FrameBuffer_DX12()
	{
		rtvHeap->Release();
		for (auto& r : renderTargets)
		{
			r->Release();
		}
	}

	void FrameBuffer_DX12::Bind()
	{
		auto handle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
		handle.ptr += idx * incrSize;
		RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList().lock()->OMSetRenderTargets(1, &handle, FALSE, nullptr);
	}

	void FrameBuffer_DX12::Unbind()
	{
		// DX12 doesn't unbind things
	}

	void FrameBuffer_DX12::Clear(const float4& colour)
	{
		auto handle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
		handle.ptr += idx * incrSize;

		float c[4] = { colour.r,colour.g,colour.b,colour.a };
		RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList().lock()->ClearRenderTargetView(handle, c, 0, nullptr);
	}

	void FrameBuffer_DX12::CreateRenderTargets(SwapChain* swapChain)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		auto* swapchain = dynamic_cast<SwapChain_DX12*>(swapChain)->swapchain.get();
		HRESULT hr;

		// make render targets
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle(rtvHeap->GetCPUDescriptorHandleForHeapStart());

		for (UINT i = 0; i < spec.sampleCount; i++)
		{
			ID3D12Resource* rt = nullptr;
			hr = swapchain->GetBuffer(i, IID_PPV_ARGS(&rt));
			DFS_ASSERT(SUCCEEDED(hr));
			renderTargets[i].reset(rt);

			D3D12_RESOURCE_DESC texDesc = {};
			texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
			texDesc.Alignment = 0;
			texDesc.Width = dim.x;
			texDesc.Height = dim.y;
			texDesc.DepthOrArraySize = 1;
			texDesc.MipLevels = 1;
			texDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			texDesc.SampleDesc.Count = 1;
			texDesc.SampleDesc.Quality = 0;
			texDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
			texDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

			D3D12_RENDER_TARGET_VIEW_DESC rtvDesc = {};
			rtvDesc.Format = texDesc.Format;
			rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

			device.lock()->CreateRenderTargetView(rt, &rtvDesc, rtvHandle);
			rtvHandle.ptr += incrSize;

		}
	}

	void FrameBuffer_DX12::CreateOffscreenRenderTargets(const uint2& dim)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		HRESULT hr;

		D3D12_RESOURCE_DESC texDesc = {};
		texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		texDesc.Alignment = 0;
		texDesc.Width = dim.x;
		texDesc.Height = dim.y;
		texDesc.DepthOrArraySize = 1;
		texDesc.MipLevels = 1;
		texDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		texDesc.SampleDesc.Count = 1;
		texDesc.SampleDesc.Quality = 0;
		texDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		texDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

		D3D12_HEAP_PROPERTIES heapProps = {};
		heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;

		D3D12_RENDER_TARGET_VIEW_DESC rtvDesc = {};
		rtvDesc.Format = texDesc.Format;
		rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle(rtvHeap->GetCPUDescriptorHandleForHeapStart());

		for (UINT i = 0; i < spec.sampleCount; i++)
		{
			ID3D12Resource* offscreenTarget = nullptr;
			hr = device.lock()->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &texDesc, D3D12_RESOURCE_STATE_RENDER_TARGET, nullptr, IID_PPV_ARGS(&offscreenTarget));
			DFS_ASSERT(SUCCEEDED(hr));
			renderTargets[i].reset(offscreenTarget);

			device.lock()->CreateRenderTargetView(offscreenTarget, &rtvDesc, rtvHandle);
			rtvHandle.ptr += incrSize;
		}
	}

	unsigned int FrameBuffer_DX12::GetCurrentBufferIndex()
	{
		return idx;
	}

	ID3D12Resource* FrameBuffer_DX12::GetCurrentBackBuffer()
	{
		return renderTargets[idx].get();
	}

	D3D12_CPU_DESCRIPTOR_HANDLE FrameBuffer_DX12::GetRTVHandle()
	{
		auto handle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
		handle.ptr += idx * incrSize;
		return handle;
	}

	const FrameBufferSpec& FrameBuffer_DX12::GetSpec() const
	{
		return spec;
	}

}