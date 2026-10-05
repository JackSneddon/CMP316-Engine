#include "Buffer.h"
#include "RendererBackend.h"

#include "Defenestrate/Subsystems/Implementations/Renderer/Buffer_DX12.h"

namespace Defenestrate
{
	inline std::shared_ptr<VertexBuffer> VertexBuffer::CreateBuffer(const uint32_t& count)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<VertexBuffer_DX12>(count);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a vertex buffer with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
	inline std::shared_ptr<VertexBuffer> VertexBuffer::CreateBuffer(float* vertices, const uint32_t& count)
	{
		switch (RendererBackend::GetAPI())
		{

		case RendererBackend::API::DX12:
			return std::make_unique<VertexBuffer_DX12>(vertices, count);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a vertex buffer with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
	inline std::shared_ptr<IndexBuffer> IndexBuffer::CreateBuffer(uint32_t* indices, const uint32_t& count)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<IndexBuffer_DX12>(indices, count);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create an index buffer with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}