#include "Defenestrate/Subsystems/Renderer/Buffer.h"

namespace Defenestrate
{
	class VertexBuffer_DX12 final : public VertexBuffer
	{
	public:
		VertexBuffer_DX12(const uint32_t& count);
		VertexBuffer_DX12(float* vertices, const uint32_t& count);
		virtual ~VertexBuffer_DX12();

	};

	class IndexBuffer_DX12 final : public IndexBuffer
	{
	public:
		IndexBuffer_DX12(uint32_t* indices, const uint32_t& count);
		virtual ~IndexBuffer_DX12();
	};
}