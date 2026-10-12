#pragma once
#include "Defenestrate/Subsystems/Renderer/UniformBuffer.h"
#include <d3d12.h>
#include <dxgi1_6.h>


namespace Defenestrate
{
	class UniformBuffer_DX12 final : public UniformBuffer
	{
	public:
		UniformBuffer_DX12(const uint32_t& size, const uint32_t& binding, const BufferType& type);
		virtual ~UniformBuffer_DX12();

		virtual void Bind() final override;
		virtual void Unbind() final override;

		virtual void SetData(const void* data, const uint32_t& size, const uint32_t& offset = 0) final override;
		virtual void SetData(const uint32_t& size, const uint32_t& offset, std::function<void(void*)> writer) final override;


	private:
		uint32_t slot = 0;
		ID3D12DescriptorHeap* heap = nullptr;
		ID3D12Resource* buffer = nullptr;
		BufferType bufferType;
	};
}