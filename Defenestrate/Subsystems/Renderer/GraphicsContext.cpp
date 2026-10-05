#include "GraphicsContext.h"
#include "RendererBackend.h"

#include "Defenestrate/Subsystems/Implementations/Renderer/GraphicsContext_DX12.h"

namespace Defenestrate
{
	inline std::shared_ptr<GraphicsContext> GraphicsContext::CreateContext(void* window)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<GraphicsContext_DX12>(window);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a graphics context with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}