#include "Defenestrate/Subsystems/Renderer/FrameBuffer.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class FrameBuffer_DX12 final : public FrameBuffer
	{
	public:
		FrameBuffer_DX12(const FrameBufferSpec& spec);
		virtual ~FrameBuffer_DX12();

		virtual void Bind() final override;
		virtual void Unbind() final override;

		virtual void Resize(const uint2& dims) final override;

		virtual void ClearAttachment(const uint32_t& index, int val) final override;

		virtual uint32_t GetColourAtachmentRendererID(const uint32_t& index = 0) const final override;

		virtual const FrameBufferSpec& GetSpec() const final override;
	private:
		FrameBufferSpec spec;
		std::unique_ptr<ID3D12DescriptorHeap> rtvHeap = nullptr;
	};
}