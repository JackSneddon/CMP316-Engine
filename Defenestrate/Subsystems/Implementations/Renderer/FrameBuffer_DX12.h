#include "Defenestrate/Subsystems/Renderer/FrameBuffer.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class FrameBuffer_DX12 final : public FrameBuffer
	{
		friend class SwapChain_DX12;
	public:
		FrameBuffer_DX12(const FrameBufferSpec& spec);
		virtual ~FrameBuffer_DX12();

		virtual void Bind() final override;
		virtual void Unbind() final override;

		virtual void Clear(const float4& colour) final override;

		virtual void CreateRenderTargets(SwapChain* swapChain) final override;

		virtual const FrameBufferSpec& GetSpec() const final override;
	private:
		FrameBufferSpec spec;
		std::unique_ptr<ID3D12DescriptorHeap> rtvHeap = nullptr;
		std::vector<std::unique_ptr<ID3D12Resource>> renderTargets;
		UINT idx = 0;
		UINT incrSize = 0;
	};
}