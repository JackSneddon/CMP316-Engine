#include "Buffer_DX12.h"

namespace Defenestrate
{
	VertexBuffer_DX12::VertexBuffer_DX12(const uint32_t& count)
	{
	}

	VertexBuffer_DX12::VertexBuffer_DX12(float* vertices, const uint32_t& count)
	{
	}

	VertexBuffer_DX12::~VertexBuffer_DX12()
	{
	}

	void VertexBuffer_DX12::Bind()
	{
	}

	void VertexBuffer_DX12::Unbind()
	{
	}

	void VertexBuffer_DX12::SetData(const void* data, const uint32_t& count)
	{
	}

	const BufferLayout& VertexBuffer_DX12::GetLayout() const
	{
		// TODO: insert return statement here
	}

	void VertexBuffer_DX12::SetLayout(const BufferLayout& layout)
	{
	}







	IndexBuffer_DX12::IndexBuffer_DX12(uint32_t* indices, const uint32_t& count)
	{

	}

	IndexBuffer_DX12::~IndexBuffer_DX12()
	{
	}

	void IndexBuffer_DX12::Bind() const
	{
	}

	void IndexBuffer_DX12::Unbind() const
	{
	}

	uint32_t IndexBuffer_DX12::GetCount() const
	{
		return 0;
	}
}