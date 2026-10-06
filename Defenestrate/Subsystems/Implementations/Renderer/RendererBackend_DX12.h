#pragma once
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"

namespace Defenestrate
{
	class RendererBackend_DX12 final : public RendererBackend
	{
	public:
		RendererBackend_DX12();
		~RendererBackend_DX12();
		DISABLE_COPY_MOVE(RendererBackend_DX12)

	public:
		virtual void Init(WindowHandle windHandle, std::shared_ptr<Platform> platformPtr) override final;
		virtual void Clear(const float4& colour) override final;

		virtual void DrawIndexed() override final;
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;

		std::shared_ptr<Platform> platform;
	};
}