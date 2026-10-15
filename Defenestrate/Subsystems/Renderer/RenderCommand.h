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
		/// Prepares the rendering backend to start drawing the new frame.
		/// </summary>
		static void BeginFrame()
		{
			backend->BeginFrame();
		}
		/// <summary>
		/// Clears all windows and render targets.
		/// MAKE SURE TO CALL THIS AFTER SetSceneTarget() !!
		/// </summary>
		/// <param name="colour">Colour to clear with</param>
		static void Clear(const float4& colour)
		{
			backend->Clear(colour);
		}
		/// <summary>
		/// Set the frame buffer that the scene will be rendererd to.
		/// Should be the same size as the primary monitor.
		/// </summary>
		/// <param name="target">Frame buffer to render to</param>
		static void SetSceneTarget(FrameBufferRef target)
		{
			backend->SetSceneTarget(target);
		}
		/// <summary>
		/// Draw primitives indexed and instanced.
		/// </summary>
		/// <param name="indicesPerInstance">Number of indices read from the index buffer for each instance.</param>
		/// <param name="instanceCount">Number of instances to draw.</param>
		/// <param name="startIndex">The location of the first index read by the GPU from the index buffer.</param>
		/// <param name="startVertex">A value added to each index before reading a vertex from the vertex buffer.</param>
		/// <param name="startInstance">A value added to each index before reading per-instance data from a vertex buffer.</param>
		static void DrawIndexedInstanced(const uint& indicesPerInstance, const uint& instanceCount, const uint& startIndex, const uint& startVertex, const uint& startInstance)
		{
			backend->DrawIndexedInstanced(indicesPerInstance, instanceCount, startIndex, startVertex, startInstance);
		}
		/// <summary>
		/// Draws primitives instanced but not indexed.
		/// </summary>
		/// <param name="vertsPerInstance">Number of vertices to draw.</param>
		/// <param name="instanceCount">Number of instances to draw.</param>
		/// <param name="startVertex">Index of the first vertex.</param>
		/// <param name="startInstance">A value added to each index before reading per-instance data from a vertex buffer.</param>
		static void DrawInstanced(const uint& vertsPerInstance, const uint& instanceCount, const uint& startVertex, const uint& startInstance)
		{
			backend->DrawInstanced(vertsPerInstance, instanceCount, startVertex, startInstance);
		}
		/// <summary>
		/// Copies the part of the scene buffer that the provided window intersects to that windows back buffer.
		/// </summary>
		/// <param name="swapChain">Swapchain to copy to.</param>
		/// <param name="scene">Scene buffer to copy from.</param>
		static void CopySceneCutout(SwapChainRef swapChain, FrameBufferRef scene)
		{
			backend->CopySceneCutout(swapChain, scene);
		}
		/// <summary>
		/// Ends the current frame and presents all swapchains.
		/// </summary>
		static void EndFrame()
		{
			backend->EndFrame();
		}
		/// <summary>
		/// Initialise the UI backend.
		/// </summary>
		static void InitUI()
		{
			backend->InitUI();
		}
		/// <summary>
		/// Gets ready to start drawing UI calls
		/// </summary>
		static void BeginUI()
		{
			backend->BeginUI();
		}
		/// <summary>
		/// Finishes UI rendering
		/// </summary>
		static void EndUI()
		{
			backend->EndUI();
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