#pragma once
#include "Buffer.h"
#include "Defenestrate/common.h"

namespace Defenestrate
{
	class VertexArray
	{
		using VertexArrayRef = std::shared_ptr<VertexArray>;
	public:
		virtual ~VertexArray() = default;

		virtual void Bind() = 0;
		virtual void Unbind() = 0;

		virtual void AddVertexBuffer(const VertexBufferRef& buffer) = 0;
		virtual void SetIndexBuffer(const IndexBufferRef& buffer) = 0;

		virtual const std::vector<VertexBufferRef>& GetVertexBuffers() const = 0;
		virtual const IndexBufferRef& GetIndexBuffer() const = 0;

		static VertexArrayRef CreateVertexArray();
	};
	using VertexArrayRef = std::shared_ptr<VertexArray>;
}
