#include "Buffer.h"
#include "RendererBackend.h"

#include "Defenestrate/Subsystems/Implementations/Renderer/Buffer_DX12.h"

namespace Defenestrate
{
	VertexBufferRef VertexBuffer::CreateBuffer(void* vertices, const uint32_t& count, const size_t& vertexSizeBytes)
	{
		switch (RendererBackend::GetAPI())
		{

		case RendererBackend::API::DX12:
			return std::make_shared<VertexBuffer_DX12>(vertices, count, vertexSizeBytes);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a vertex buffer with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
	IndexBufferRef IndexBuffer::CreateBuffer(uint32_t* indices, const uint32_t& count)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_shared<IndexBuffer_DX12>(indices, count);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create an index buffer with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}