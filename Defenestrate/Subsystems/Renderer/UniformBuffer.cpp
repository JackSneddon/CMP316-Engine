#include "UniformBuffer.h"
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"

#include "Defenestrate/Subsystems/Implementations/Renderer/UniformBuffer_DX12.h"

namespace Defenestrate
{
	std::shared_ptr<UniformBuffer> UniformBuffer::CreateUBuffer(const uint32_t& size, const uint32_t& binding)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<UniformBuffer_DX12>(size, binding);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a uniform buffer with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}