#pragma once
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include <Defenestrate/../Resources/Shaders/RendererCommon.h>

namespace Defenestrate
{
	class BufferLayout
	{
	public:
		BufferLayout() {};
		template<typename T> BufferLayout()
		{
			CalculateOffsetStride<T>();
		}

		uint32_t GetStride() const { return stride; }
	private:
		/// <summary>
		/// Sets the stride member to the size in bytes of the specified type.
		/// </summary>
		/// <typeparam name="T">The type whose size (in bytes) is used to set the stride.</typeparam>
		template<typename T>
		void CalculateOffsetStride()
		{
			stride = sizeof(T);
		}

	private:
		uint32_t stride=0;
	};

	class VertexBuffer
	{
		using VertexBufferRef = std::shared_ptr<VertexBuffer>;
	public:
		virtual ~VertexBuffer() = default;

		virtual void Bind() = 0;
		virtual void Unbind() = 0;

		virtual const BufferLayout& GetLayout() const = 0;
		virtual void SetLayout(const BufferLayout& layout) = 0;

		virtual uint32_t Count() const = 0;

		static VertexBufferRef CreateBuffer(const uint32_t& count);
		static VertexBufferRef CreateBuffer(VS_IN* vertices, const uint32_t& count);
	};
	using VertexBufferRef = std::shared_ptr<VertexBuffer>;

	class IndexBuffer
	{
		using IndexBufferRef = std::shared_ptr<IndexBuffer>;
	public:
		virtual ~IndexBuffer() = default;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		virtual uint32_t GetCount() const = 0;

		static IndexBufferRef CreateBuffer(uint32_t* indices, const uint32_t& count);
	};
	using IndexBufferRef = std::shared_ptr<IndexBuffer>;

}