#include "Application/Game.h"


Game::Game(const Defenestrate::EngineConfig& conf) : App(conf)
{
	// do something special here :)
}

void Game::StartApp()
{
	App::StartApp();

	// create a swap chain for each window
	swapChains.resize(3);
	auto platform = Defenestrate::Core::serviceLocator.Get< Defenestrate::Platform>();
	uint2 monitorDim = platform->GetDesktopSize();
	uint2 winDim = { 200, 500 };
	int i = 0;
	for (auto& sc : swapChains)
	{
		Defenestrate::WindowDesc winDesc = {};
		winDesc.dimensions = winDim; std::swap(winDim.x, winDim.y);
		winDesc.title = "I am a window";

		Defenestrate::SwapChainDesc desc = {};
		desc.bufferCount = 2;
		desc.dimensions = winDesc.dimensions;
		desc.windowHandle = platform->MakeWindow(winDesc);
		desc.rawWindowHandle = platform->GetWindowRawHandle(desc.windowHandle);

		platform->MoveWindowTo(desc.windowHandle, winDesc.dimensions);

		sc = Defenestrate::SwapChain::CreateSwapChain(desc);
		sc->SetScissor(winDesc.dimensions, winDesc.dimensions);

		Defenestrate::FrameBufferSpec fbSpec = {};
		fbSpec.swapchainTarget = true;
		fbSpec.dimensions = winDesc.dimensions;
		fbSpec.sampleCount = 2;

		auto fb = Defenestrate::FrameBuffer::CreateBuffer(fbSpec);
		fb->CreateRenderTargets(sc.get());
		sc->SetFrameBuffer(fb);
		i++;
		if (i >= 2) break;
	}
	{
		auto& sc = swapChains[2];
		Defenestrate::WindowDesc winDesc = {};
		winDesc.dimensions = { 1920,1080};
		winDesc.title = "I am a window in the middle for posterity";

		Defenestrate::SwapChainDesc desc = {};
		desc.bufferCount = 2;
		desc.dimensions = winDesc.dimensions;
		desc.windowHandle = platform->MakeWindow(winDesc);
		desc.rawWindowHandle = platform->GetWindowRawHandle(desc.windowHandle);

		platform->MoveWindowTo(desc.windowHandle, {100,100});

		sc = Defenestrate::SwapChain::CreateSwapChain(desc);
		sc->SetScissor(monitorDim / 2, winDesc.dimensions);

		Defenestrate::FrameBufferSpec fbSpec = {};
		fbSpec.swapchainTarget = true;
		fbSpec.dimensions = winDesc.dimensions;
		fbSpec.sampleCount = 2;

		auto fb = Defenestrate::FrameBuffer::CreateBuffer(fbSpec);
		fb->CreateRenderTargets(sc.get());
		sc->SetFrameBuffer(fb);
	}

	// create offscreen buffer
	Defenestrate::FrameBufferSpec fbSpec = {};
	fbSpec.swapchainTarget = true;
	fbSpec.dimensions = monitorDim;
	fbSpec.sampleCount = 2;
	sceneTarget = Defenestrate::FrameBuffer::CreateBuffer(fbSpec);
	sceneTarget->CreateOffscreenRenderTargets(monitorDim);



	VS_IN vertices[] = {
		// x,    y,    z
		{{0.0f, 0.0f, 0.0f}},  // Vertex 0: bottom-left
		{{100.0f, 0.0f, 0.0f}},  // Vertex 1: bottom-right
		{{0.0f, 100.0f, 0.0f}},  // Vertex 2: top-left
		{{100.0f, 100.0f, 0.0f}}   // Vertex 3: top-right
	};
	uint32_t indices[] = { 0,2,1, 2,3,1 };
	uint32_t indices2[] = { 0,1,2, 2,1,3 };
	vBuff = Defenestrate::VertexBuffer::CreateBuffer(vertices, sizeof(vertices) / sizeof(VS_IN));
	iBuff = Defenestrate::IndexBuffer::CreateBuffer(indices, sizeof(indices) / sizeof(uint32_t));
	iBuff2 = Defenestrate::IndexBuffer::CreateBuffer(indices2, sizeof(indices) / sizeof(uint32_t));
}

void Game::CloseApp()
{
}

void Game::OnTick(const float& dt)
{
}

void Game::OnPhysicsTick(const float& ft)
{

}

void Game::OnRender()
{
	Defenestrate::RenderCommand::BeginFrame();
	Defenestrate::RenderCommand::SetSceneTarget(sceneTarget);
	Defenestrate::RenderCommand::Clear(float4(0.5f, 1.f, 1.f, 1.f));
	vBuff->Bind();
	iBuff->Bind();
	for (int i{};i<10;i++)
	{ 
		if (i % 2) iBuff2->Bind();
		Defenestrate::RenderCommand::DrawIndexedInstanced(6,1,0,0,0); 
	}
	for (auto& sc : swapChains)
	{
		Defenestrate::RenderCommand::CopySceneCutout(sc, sceneTarget);
	}
	Defenestrate::RenderCommand::EndFrame();
}