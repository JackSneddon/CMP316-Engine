#pragma once

#include "RendererBackend.h"
#include <memory>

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
		/// <summary>
		/// Gets the underlying backend implementation.
		/// </summary>
		/// <typeparam name="T">Implementation</typeparam>
		/// <returns>Shared ptr to the backend</returns>
		template<typename T>
		static std::shared_ptr<T> GetBackendAs()
		{
			return std::reinterpret_pointer_cast<T>(backend);
		}
		/// <summary>
		/// Gets the underlying graphics context implementation.
		/// </summary>
		/// <typeparam name="T">Implementation</typeparam>
		/// <returns>Weak ptr to the context</returns>
		template<typename T>
		static std::weak_ptr<T> GetGraphicsContextAs()
		{
			return std::reinterpret_pointer_cast<T>(backend->GetContext());
		}
	private:
		static std::shared_ptr<RendererBackend> backend;
	};
}