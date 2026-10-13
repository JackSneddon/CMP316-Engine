#pragma once
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"
#include "Buffer.h"
#include "FrameBuffer.h"
#include "GraphicsContext.h"
#include "Shader.h"
#include "SwapChain.h"
#include "UniformBuffer.h"
#include "VertexArray.h"
#include <Defenestrate/../Shaders/RendererCommon.h>
#include "Pipeline.h"

namespace Defenestrate
{
	class Renderer
	{
	public:
		Renderer() = default;
		DISABLE_COPY_MOVE(Renderer)
		~Renderer() = default;

	public:
		/// <summary>
		/// Initialise the renderer.
		/// Creates all buffers and starts the renderer backend.
		/// </summary>
		/// <returns>True if successfull</returns>
		bool Init();
		/// <summary>
		/// Shut down the renderer and release all memory.
		/// </summary>
		/// <returns>True if successfull</returns>
		bool Shutdown();

		/// <summary>
		/// Uploads camera data to the GPU.
		/// Sets which shaders get used.
		/// Starts a new batch.
		/// </summary>
		void StartFrame(/*Some camera goes here*/);
		/// <summary>
		/// Draws a quad to the screen.
		/// </summary>
		/// <param name="transform">The transform matrix of the quad</param>
		/// <param name="colour">The colour of the quad</param>
		void DrawQuad(const mat4& transform, const float4& colour);
		//TODO: DrawQuad with texture
		/// <summary>
		/// Flushes active batch to the GPU.
		/// </summary>
		void EndFrame();


	private:
		/// <summary>
		/// Resets batch.
		/// </summary>
		void StartBatch();
		/// <summary>
		/// Sends current batch to the GPU.
		/// </summary>
		void FlushBatch();
		/// <summary>
		/// Flushes then starts a new batch.
		/// </summary>
		void NextBatch();

	private:
		struct Vertex
		{
			float3 pos;
			float4 colour;
			float2 uv;
		};

		struct RendererData
		{
			static const uint32_t MaxQuads = 4096;
			static const uint32_t MaxVertices = MaxQuads * 4;
			static const uint32_t MaxIndices = MaxQuads * 6;
			//TODO: max textures


		};

	};
}