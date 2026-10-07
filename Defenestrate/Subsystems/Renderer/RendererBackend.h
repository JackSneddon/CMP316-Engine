#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include "Defenestrate/Platform/Platform.h"
#include "Defenestrate/Subsystems/Renderer/GraphicsContext.h"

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
		
		virtual void Init(WindowHandle windHandle, std::shared_ptr<Platform> platformPtr) = 0;
		virtual void Clear(const float4& colour) = 0;
		
		virtual void DrawIndexed() = 0;

		virtual std::shared_ptr<GraphicsContext> GetContext() = 0;

		static void SetAPI(const API& chosen);
		static API GetAPI() { return api; };
		static std::shared_ptr<RendererBackend> Create();

	private:
		static bool apiSet;
		static API api;
	};
}