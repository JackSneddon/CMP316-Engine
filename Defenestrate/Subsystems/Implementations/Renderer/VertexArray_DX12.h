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

		virtual void AddVertexBuffer(const std::shared_ptr<VertexBuffer>& buffer) final override;
		virtual void SetIndexBuffer(const std::shared_ptr<IndexBuffer>& buffer) final override;

		virtual const std::vector<std::shared_ptr<VertexBuffer>>& GetVertexBuffers() const final override;
		virtual const std::shared_ptr<IndexBuffer>& GetIndexBuffer() const final override;
	};
}