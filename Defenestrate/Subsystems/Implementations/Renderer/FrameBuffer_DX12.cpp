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
		hr = device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&_rtvHeap));
		DFS_ASSERT(SUCCEEDED(hr));
		rtvHeap.reset(_rtvHeap);

		if (spec.hasDSV)
		{
			D3D12_DESCRIPTOR_HEAP_DESC dsvHeapDesc = {};
			dsvHeapDesc.NumDescriptors = 1;
			dsvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
			dsvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

			ID3D12DescriptorHeap* _dsvHeap = nullptr;
			hr = device->CreateDescriptorHeap(&dsvHeapDesc, IID_PPV_ARGS(&_dsvHeap));
			DFS_ASSERT(SUCCEEDED(hr));
			dsvHeap.reset(_dsvHeap);
		}

		renderTargets.resize(spec.sampleCount);
		incrSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);;
	}

	FrameBuffer_DX12::~FrameBuffer_DX12()
	{
		rtvHeap->Release();
		for (auto& r : renderTargets)
		{
			r->Release();
		}

		dsvHeap->Release();
		DSV->Release();
	}

	void FrameBuffer_DX12::Bind()
	{
		if (!spec.swapchainTarget) idx = (idx + 1) % spec.sampleCount;
		auto handle = GetRTVHandle();

		if (spec.hasDSV)
		{
			auto dHandle = dsvHeap->GetCPUDescriptorHandleForHeapStart();
			RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList()->OMSetRenderTargets(1, &handle, FALSE, &dHandle);
			return;
		}
		RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList()->OMSetRenderTargets(1, &handle, FALSE, nullptr);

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
		auto cmdList = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList();
		cmdList->ClearRenderTargetView(handle, c, 0, nullptr);

		if (spec.hasDSV);
		cmdList->ClearDepthStencilView(dsvHeap->GetCPUDescriptorHandleForHeapStart(), D3D12_CLEAR_FLAG_DEPTH, 0.f, 0, 0, nullptr);
	}

	void FrameBuffer_DX12::CreateRenderTargets(SwapChain* swapChain)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		auto* swapchain = dynamic_cast<SwapChain_DX12*>(swapChain)->swapchain.get();
		HRESULT hr;

		// make render targets
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle(rtvHeap->GetCPUDescriptorHandleForHeapStart());

		// colour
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

			device->CreateRenderTargetView(rt, &rtvDesc, rtvHandle);
			rtvHandle.ptr += incrSize;

		}

		// depth
		if (!spec.hasDSV) return;
		D3D12_RESOURCE_DESC texDesc = {};
		texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		texDesc.Alignment = 0;
		texDesc.Width = dim.x;
		texDesc.Height = dim.y;
		texDesc.DepthOrArraySize = 1;
		texDesc.MipLevels = 1;
		texDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		texDesc.SampleDesc.Count = 1;
		texDesc.SampleDesc.Quality = 0;
		texDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		texDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

		D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
		dsvDesc.Format = texDesc.Format;
		dsvDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
		dsvDesc.Flags = D3D12_DSV_FLAG_NONE;

		D3D12_CLEAR_VALUE optClear = {};
		optClear.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		optClear.DepthStencil.Depth = 1.0f;
		optClear.DepthStencil.Stencil = 0;

		D3D12_HEAP_PROPERTIES heapProps = {};
		heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;

		ID3D12Resource* dsv = nullptr;
		hr = device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &texDesc, D3D12_RESOURCE_STATE_DEPTH_WRITE, &optClear, IID_PPV_ARGS(&dsv));
		DFS_ASSERT(SUCCEEDED(hr));
		DSV.reset(dsv);

		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = dsvHeap->GetCPUDescriptorHandleForHeapStart();
		device->CreateDepthStencilView(DSV.get(), &dsvDesc, dsvHandle);
	}

	void FrameBuffer_DX12::CreateOffscreenRenderTargets(const uint2& dim)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		HRESULT hr;

		// colour
		{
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
				hr = device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &texDesc, D3D12_RESOURCE_STATE_PRESENT, nullptr, IID_PPV_ARGS(&offscreenTarget));
				DFS_ASSERT(SUCCEEDED(hr));
				renderTargets[i].reset(offscreenTarget);

				device->CreateRenderTargetView(offscreenTarget, &rtvDesc, rtvHandle);
				rtvHandle.ptr += incrSize;
			}
		}

		// depth
		if (!spec.hasDSV) return;
		D3D12_RESOURCE_DESC texDesc = {};
		texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		texDesc.Alignment = 0;
		texDesc.Width = dim.x;
		texDesc.Height = dim.y;
		texDesc.DepthOrArraySize = 1;
		texDesc.MipLevels = 1;
		texDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		texDesc.SampleDesc.Count = 1;
		texDesc.SampleDesc.Quality = 0;
		texDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		texDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

		D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
		dsvDesc.Format = texDesc.Format;
		dsvDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
		dsvDesc.Flags = D3D12_DSV_FLAG_NONE;

		D3D12_CLEAR_VALUE optClear = {};
		optClear.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		optClear.DepthStencil.Depth = 1.0f;
		optClear.DepthStencil.Stencil = 0;

		D3D12_HEAP_PROPERTIES heapProps = {};
		heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;

		ID3D12Resource* dsv = nullptr;
		hr = device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &texDesc, D3D12_RESOURCE_STATE_DEPTH_WRITE, &optClear, IID_PPV_ARGS(&dsv));
		DFS_ASSERT(SUCCEEDED(hr));
		DSV.reset(dsv);

		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = dsvHeap->GetCPUDescriptorHandleForHeapStart();
		device->CreateDepthStencilView(DSV.get(), &dsvDesc, dsvHandle);
	}

	unsigned int FrameBuffer_DX12::GetCurrentBufferIndex()
	{
		return idx;
	}

	ID3D12Resource* FrameBuffer_DX12::GetCurrentBackBuffer()
	{
		return renderTargets[GetCurrentBufferIndex()].get();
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