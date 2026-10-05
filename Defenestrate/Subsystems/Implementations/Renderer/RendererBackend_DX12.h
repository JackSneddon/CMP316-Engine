#pragma once
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"

namespace Defenestrate
{
	class RendererBackend_DX12 final : public RendererBackend
	{
	public:
		RendererBackend_DX12() = default;
		~RendererBackend_DX12() = default;
		DISABLE_COPY_MOVE(RendererBackend_DX12)

	public:
		virtual void Init() override final;
		virtual void Clear(const float4& colour) override final;

		virtual void DrawIndexed() override final;
	};
}