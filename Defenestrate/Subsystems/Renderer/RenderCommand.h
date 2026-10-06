#pragma once

#include "RendererBackend.h"

namespace Defenestrate
{
	class RenderCommand
	{
	public:
		static void Init(std::shared_ptr<RendererBackend> impl, WindowHandle windHandle, std::shared_ptr<Platform> platformPtr)
		{
			backend = impl;
			backend->Init(windHandle, platformPtr);
		}
		static void Clear(const float4& colour)
		{
			backend->Clear(colour);
		}
		static void DrawIndexed()
		{
			backend->DrawIndexed();
		}
	private:
		static std::shared_ptr<RendererBackend> backend;
	};
}