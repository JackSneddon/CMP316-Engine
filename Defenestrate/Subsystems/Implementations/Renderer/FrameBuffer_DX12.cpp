#include "FrameBuffer_DX12.h"
#include "RendererBackend_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"

namespace Defenestrate
{
	FrameBuffer_DX12::FrameBuffer_DX12(const FrameBufferSpec& spec)
	{
		auto device = RenderCommand::GetBackendAs<RendererBackend_DX12>()->RendererBackend_DX12::GetDevice();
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

		// make render targets
		UINT rtvIncr = device.lock()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
		{
			D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle(rtvHeap->GetCPUDescriptorHandleForHeapStart());

			for (UINT i = 0; i < spec.sampleCount; i++)
			{
				//hr = swap
				DFS_ASSERT(SUCCEEDED(hr));

			}
		}
	}

	FrameBuffer_DX12::~FrameBuffer_DX12()
	{
		rtvHeap->Release();
	}

	void FrameBuffer_DX12::Bind()
	{
	}

	void FrameBuffer_DX12::Unbind()
	{
	}

	void FrameBuffer_DX12::Resize(const uint2& dims)
	{
	}

	void FrameBuffer_DX12::ClearAttachment(const uint32_t& index, int val)
	{
	}

	uint32_t FrameBuffer_DX12::GetColourAtachmentRendererID(const uint32_t& index) const
	{
		return 0;
	}

	const FrameBufferSpec& FrameBuffer_DX12::GetSpec() const
	{
		return spec;
	}

}