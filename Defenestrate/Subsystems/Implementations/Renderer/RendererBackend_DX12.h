#pragma once
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"
#include "Defenestrate/Subsystems/Renderer/GraphicsContext.h"

namespace Defenestrate
{
	class ImGUI_DX12;

	class RendererBackend_DX12 final : public RendererBackend
	{
	public:
		RendererBackend_DX12();
		~RendererBackend_DX12();
		DISABLE_COPY_MOVE(RendererBackend_DX12)

	public:
		virtual void Init(std::shared_ptr<Platform> platformPtr) override final;
		
		virtual void BeginFrame() final override;
		virtual void Clear(const float4& colour) final override;
		virtual void SetSceneTarget(FrameBufferRef target) final override;

		virtual void DrawIndexedInstanced(const uint& indicesPerInstance, const uint& instanceCount, const uint& startIndex, const uint& startVertex, const uint& startInstance) final override;
		virtual void DrawInstanced(const uint& vertsPerInstance, const uint& instanceCount, const uint& startVertex, const uint& startInstance) final override;

		virtual void CopySceneCutout(SwapChainRef swapChain, FrameBufferRef scene) final override;
		virtual void EndFrame() final override;

		virtual void InitUI() final override;
		virtual void BeginUI() final override;
		virtual void EndUI() final override;

	public: // get DX12 components
		std::shared_ptr<GraphicsContext> GetContext() override final;
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;

		std::shared_ptr<Platform> platform;
		std::shared_ptr<GraphicsContext> context;

		std::unique_ptr<ImGUI_DX12> imguiImpl;
	};
}