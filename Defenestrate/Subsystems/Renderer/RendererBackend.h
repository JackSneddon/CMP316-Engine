#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include "Defenestrate/Platform/Platform.h"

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

		static void SetAPI(const API& chosen);
		static API GetAPI() { return api; };
		static inline std::unique_ptr<RendererBackend> Create();
	private:
		static bool apiSet;
		static API api;
	};
}