#include "Application/Game.h"


Game::Game(const Defenestrate::EngineConfig& conf) : App(conf)
{
	// do something special here :)
}

void Game::StartApp()
{
	App::StartApp();



	Defenestrate::InputLayoutDescription shaderLayout = {};
	shaderLayout.AddRootConstant(1, 0);
	shaderLayout.AddSRV(0);
	shaderLayout.AddCBV(1);
	shaderLayout.AddStaticSampler(0, false, Defenestrate::TextureAddressMode::WRAP);
	
	Defenestrate::PipelineDescription pipelineDesc = {}; // use default values
	pipelineDesc.SetVertexShader(L"vert");
	pipelineDesc.SetPixelShader(L"pix");

	pipelineState = Defenestrate::PipelineState::MakePipeline(pipelineDesc, Defenestrate::ShaderInputLayout::MakeInputLayout(shaderLayout));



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
		winDesc.dimensions = { 640,480 };
		winDesc.title = "I am a window in the middle for posterity";

		Defenestrate::SwapChainDesc desc = {};
		desc.bufferCount = 2;
		desc.dimensions = winDesc.dimensions;
		desc.windowHandle = platform->MakeWindow(winDesc);
		desc.rawWindowHandle = platform->GetWindowRawHandle(desc.windowHandle);

		platform->MoveWindowTo(desc.windowHandle, { 100,100 });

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

	instanceBufferSize = ROUNDUP(instanceBufferSize, 65536);
	instanceDataBuffer = Defenestrate::UniformBuffer::CreateUBuffer(instanceBufferSize, 1, Defenestrate::UniformBuffer::BufferType::ShaderResource);

	frameDataBufferSize = ROUNDUP(sizeof(FrameData), 256);
	frameDataBuffer = Defenestrate::UniformBuffer::CreateUBuffer(frameDataBufferSize, 2, Defenestrate::UniformBuffer::BufferType::ConstantBuffer);


	// create default texture
	auto resourceManager = Defenestrate::Core::serviceLocator.Get<Defenestrate::ResourceManager>();
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("DefaultTexture", "Resources/Textures/default.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("ant", "Resources/Textures/antIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("caterpillar", "Resources/Textures/caterpillarIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("cicada", "Resources/Textures/cicadaIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("earwig", "Resources/Textures/earwigIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("jewelWaps", "Resources/Textures/jewelWaspIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("mantis", "Resources/Textures/mantisIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("mudDauber", "Resources/Textures/mudDauberIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("slater", "Resources/Textures/slaterIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("stickInsect", "Resources/Textures/stickInsectIcon.png"));
	

	srand(time(0));
	//srand(8);
	instances.resize(maxInstances);
	int j = 0;
	for (auto& data : instances)
	{
		data.textureID = resourceManager->Get<Defenestrate::Texture>(textureHandles[j++ % textureHandles.size()])->heapIndex;

		data.colour = float4((rand() % 255), (rand() % 255), (rand() % 255), 1.f);
		data.colour.r /= 255.f;
		data.colour.g /= 255.f;
		data.colour.b /= 255.f;

		data.transform = glm::translate(float3((rand() % 15) -7.5, (rand() % 15) - 7.5, (rand() % 15) - 7.5)) * glm::rotate(float(rand() % 360), float3(0.f, 0.f, 1.f)) * glm::scale(float3((float)(rand() % 3)));
	}

	frameData.projection = glm::perspectiveLH_ZO(glm::radians(90.f), platform->GetDesktopAspectRatio(), 1000.f, 0.1f);
	frameData.view = glm::lookAtLH(glm::vec3(0, 0, -10), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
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
	pipelineState->Bind();

	Defenestrate::RenderCommand::SetSceneTarget(sceneTarget);
	Defenestrate::RenderCommand::Clear(float4(0.5f, 1.f, 1.f, 1.f));

	instanceDataBuffer->Bind();
	frameDataBuffer->Bind();

	instanceCount = 0;
	instanceDataBuffer->SetData(instanceBufferSize, 0, [&](void* dest) {
		for (auto& inst : instances)
		{
			if (instanceCount >= maxInstances) return;
			static_cast<InstanceData*>(dest)[instanceCount].transform = inst.transform;
			static_cast<InstanceData*>(dest)[instanceCount].colour = inst.colour;
			static_cast<InstanceData*>(dest)[instanceCount].textureID = inst.textureID;

			instanceCount++;
		}
		});
	frameDataBuffer->SetData(&frameData, frameDataBufferSize, 0);

	Defenestrate::RenderCommand::DrawInstanced(6,instanceCount,0,0); 

	for (auto& sc : swapChains)
	{
		Defenestrate::RenderCommand::CopySceneCutout(sc, sceneTarget);
	}
	Defenestrate::RenderCommand::EndFrame();
}