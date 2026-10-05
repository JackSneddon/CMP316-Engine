#include "RendererBackend.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/RendererBackend_DX12.h"

namespace Defenestrate
{
	RendererBackend::API RendererBackend::api = RendererBackend::API::None;
	bool RendererBackend::apiSet = false;


	void RendererBackend::SetAPI(const API& chosen)
	{
		DFS_ASSERT_MSG(!apiSet, "You cannot change the rendering api after it has been chosen!");
		apiSet = true;
		api = chosen;
	}

	inline std::unique_ptr<RendererBackend> RendererBackend::Create()
	{
		switch (api)
		{
		case API::DX12:
			DFS_INFO("Rendering Backend: DX12");
			return std::unique_ptr<RendererBackend_DX12>();
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a renderer backend withan unsuported API!");
			return nullptr;
			break;
		}
	}

}