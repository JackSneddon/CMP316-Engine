#pragma once

#include "RendererBackend.h"

namespace Defenestrate
{
	class RenderCommand
	{
	public:
		/// <summary>
		/// Sets up the render command with the provided backend.
		/// </summary>
		/// <param name="impl">Already initialised backend.</param>
		static void Init(std::shared_ptr<RendererBackend> impl)
		{
			backend = impl;
		}
		/// <summary>
		/// Clears the screen.
		/// </summary>
		/// <param name="colour">Colour to clear screen with.</param>
		static void Clear(const float4& colour)
		{
			backend->Clear(colour);
		}
		/// <summary>
		/// Draws all objects
		/// </summary>
		static void DrawIndexed()
		{
			backend->DrawIndexed();
		}

		template<typename T>
		static std::shared_ptr<T> GetBackendAs()
		{
			return std::reinterpret_pointer_cast<T>(backend);
		}
	private:
		static std::shared_ptr<RendererBackend> backend;
	};
}