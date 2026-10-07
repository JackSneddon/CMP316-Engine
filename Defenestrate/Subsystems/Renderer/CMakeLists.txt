target_sources(Engine PRIVATE
Renderer.h
 "Renderer.cpp" "RenderCommand.h" "RendererBackend.h" "RendererBackend.cpp" "Buffer.h" "Buffer.cpp" "FrameBuffer.h" "FrameBuffer.cpp" "GraphicsContext.h" "GraphicsContext.cpp" "Shader.h" "Shader.cpp" "UniformBuffer.h" "UniformBuffer.cpp" "VertexArray.h" "../Implementations/Renderer/GraphicsContext_DX12.h" "RenderCommand.cpp" "SwapChain.h" "SwapChain.cpp")