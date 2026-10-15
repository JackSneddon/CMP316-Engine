#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include "Defenestrate/Platform/Platform.h"
#include "Defenestrate/Subsystems/Renderer/GraphicsContext.h"
#include "FrameBuffer.h"
#include "SwapChain.h"

namespace Defenestrate
{
	class RendererBackend
	{
	public:
		enum class API
		{
			None=0,
			DX12=1,
		};

	public:
		virtual ~RendererBackend() = default;
		
		virtual void Init(std::shared_ptr<Platform> platformPtr) = 0;

		virtual void BeginFrame() = 0;
		virtual void Clear(const float4& colour) = 0;
		virtual void SetSceneTarget(FrameBufferRef target) = 0;
		
		virtual void DrawIndexedInstanced(const uint& indicesPerInstance, const uint& instanceCount, const uint& startIndex, const uint& startVertex, const uint& startInstance) = 0;
		virtual void DrawInstanced(const uint& vertsPerInstance, const uint& instanceCount, const uint& startVertex, const uint& startInstance) = 0;

		virtual void CopySceneCutout(SwapChainRef swapChain, FrameBufferRef scene) = 0;
		virtual void EndFrame() = 0;

		virtual void InitUI() = 0;
		virtual void BeginUI() = 0;
		virtual void EndUI() = 0;

		virtual std::shared_ptr<GraphicsContext> GetContext() = 0;

		static void SetAPI(const API& chosen);
		static API GetAPI() { return api; };
		static std::shared_ptr<RendererBackend> Create();

	private:
		static bool apiSet;
		static API api;
	};
}