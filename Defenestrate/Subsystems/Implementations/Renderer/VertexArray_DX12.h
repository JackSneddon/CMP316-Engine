#pragma once
#include "Defenestrate/Subsystems/Renderer/VertexArray.h"

namespace Defenestrate
{
	class VertexArray_DX12 final : public VertexArray
	{
	public:
		VertexArray_DX12();
		virtual ~VertexArray_DX12();

		virtual void Bind() final override;
		virtual void Unbind() final override;

		virtual void AddVertexBuffer(const VertexBufferRef& buffer) final override;
		virtual void SetIndexBuffer(const IndexBufferRef& buffer) final override;

		virtual const std::vector<VertexBufferRef>& GetVertexBuffers() const final override;
		virtual const IndexBufferRef& GetIndexBuffer() const final override;
	};
}