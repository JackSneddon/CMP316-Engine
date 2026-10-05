#include "FrameBuffer.h"
#include "RendererBackend.h"

#include "Defenestrate/Subsystems/Implementations/Renderer/FrameBuffer_DX12.h"

namespace Defenestrate
{
	inline std::shared_ptr<FrameBuffer> FrameBuffer::CreateBuffer(const FrameBufferSpec& spec)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<FrameBuffer_DX12>(spec);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a frame buffer with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}