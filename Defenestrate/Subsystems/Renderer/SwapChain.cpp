#include "RendererBackend.h"
#include "SwapChain.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/SwapChain_DX12.h"

namespace Defenestrate
{
	std::shared_ptr<SwapChain> SwapChain::CreateSwapChain(const SwapChainDesc& desc)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<SwapChain_DX12>(desc);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a swap chain with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}