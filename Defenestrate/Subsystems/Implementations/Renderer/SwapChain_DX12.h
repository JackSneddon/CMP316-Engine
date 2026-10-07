#pragma once
#include "Defenestrate/Subsystems/Renderer/SwapChain.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class SwapChain_DX12 final : public SwapChain
	{
	public:
		SwapChain_DX12(const SwapChainDesc& desc);
		virtual ~SwapChain_DX12();

		virtual void Bind();
		virtual void Unbind();

		virtual void SetScissor(const uint2& pos, const uint2& dim);

		virtual const SwapChainDesc GetDesc() const;

	private:
		SwapChainDesc description;
	};
}