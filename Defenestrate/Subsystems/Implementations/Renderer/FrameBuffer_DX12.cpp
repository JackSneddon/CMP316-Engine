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

		idx++; idx = idx >= spec.sampleCount ? 0 : idx;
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
			rtvHandle.ptr += incrSize;
		}
	}

	const FrameBufferSpec& FrameBuffer_DX12::GetSpec() const
	{
		return spec;
	}

}