#pragma once
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"
#include "Defenestrate/Subsystems/Renderer/GraphicsContext.h"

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

	public: // get DX12 components
		std::shared_ptr<GraphicsContext> GetContext() override final;
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;

		std::shared_ptr<Platform> platform;
		std::shared_ptr<GraphicsContext> context;
	};
}