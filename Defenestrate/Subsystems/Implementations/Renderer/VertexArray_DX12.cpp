#include "VertexArray_DX12.h"

namespace Defenestrate
{
	VertexArray_DX12::VertexArray_DX12()
	{
	}
	VertexArray_DX12::~VertexArray_DX12()
	{
	}
	void VertexArray_DX12::Bind()
	{
	}
	void VertexArray_DX12::Unbind()
	{
	}
	void VertexArray_DX12::AddVertexBuffer(const std::shared_ptr<VertexBuffer>& buffer)
	{
	}
	void VertexArray_DX12::SetIndexBuffer(const std::shared_ptr<IndexBuffer>& buffer)
	{
	}
	const std::vector<std::shared_ptr<VertexBuffer>>& VertexArray_DX12::GetVertexBuffers() const
	{
		return {};
	}
	const std::shared_ptr<IndexBuffer>& VertexArray_DX12::GetIndexBuffer() const
	{
		return nullptr;
	}
}