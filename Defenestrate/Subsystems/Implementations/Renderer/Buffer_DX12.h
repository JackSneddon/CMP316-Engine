#pragma once
#include "Defenestrate/Subsystems/Renderer/Buffer.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class VertexBuffer_DX12 final : public VertexBuffer
	{
	public:
		VertexBuffer_DX12(const uint32_t& count);
		VertexBuffer_DX12(VS_IN* vertices, const uint32_t& count);
		virtual ~VertexBuffer_DX12();

		virtual void Bind() final override;
		virtual void Unbind() final override;

		virtual const BufferLayout& GetLayout() const final override;
		virtual void SetLayout(const BufferLayout& layout) final override;

		virtual uint32_t Count() const final override { return count; }
	private:
		ID3D12Resource* vertexBuffer = nullptr;
		D3D12_VERTEX_BUFFER_VIEW view = {};
		uint32_t count = 0;
		BufferLayout layout;
	};

	class IndexBuffer_DX12 final : public IndexBuffer
	{
	public:
		IndexBuffer_DX12(uint32_t* indices, const uint32_t& count);
		virtual ~IndexBuffer_DX12();

		virtual void Bind() const final override;
		virtual void Unbind() const final override;

		virtual uint32_t GetCount() const final override;
	private:
		ID3D12Resource* indexBuffer = nullptr;
		D3D12_INDEX_BUFFER_VIEW view = {};
		uint32_t count;
	};
}