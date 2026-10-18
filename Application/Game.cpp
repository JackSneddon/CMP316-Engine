#include "Application/Game.h"

Game::Game(const Defenestrate::EngineConfig& conf) : App(conf)
{
	// do something special here :)
}

void Game::StartApp()
{
	App::StartApp();
	srand(time(0));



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
	swapChains.resize(3 + rand()%5);
	auto platform = Defenestrate::Core::serviceLocator.Get< Defenestrate::Platform>();
	uint2 monitorDim = platform->GetDesktopSize();

	const char* windowNames[] = {
		"Linux",
		"Frame",
		"Hi I am a window",
		"I am not a window, you are!",
		"Hi :)",
		"Window Name Here",
		"Bug",
		"Defenestrate",
		"I am rectangular",
		"Move me!",
		"Don't close me! please!",
		"The uhm oh wait. Genius will come to me. You should name it 'ErrOorEeerOOOoor'. Like window noises when they get cleaned"
	};

	for (auto& sc : swapChains)
	{
		Defenestrate::WindowDesc winDesc = {};
		winDesc.dimensions = {200 + rand()%500, 200 + rand()%500};
		winDesc.title = windowNames[rand() % _countof(windowNames)];

		Defenestrate::SwapChainDesc desc = {};
		desc.bufferCount = 2;
		desc.dimensions = winDesc.dimensions;
		desc.windowHandle = platform->MakeWindow(winDesc);
		desc.rawWindowHandle = platform->GetWindowRawHandle(desc.windowHandle);

		platform->MoveWindowTo(desc.windowHandle, { rand() % (monitorDim.x - winDesc.dimensions.x), rand() % (monitorDim.y - winDesc.dimensions.y) });

		sc = Defenestrate::SwapChain::CreateSwapChain(desc);
		sc->SetScissor(winDesc.dimensions, winDesc.dimensions);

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

void Game::OnDrawUI()
{
	static bool showDemo = false;
	static bool showOther = false;

	if (showDemo) ImGui::ShowDemoWindow();

	{
		static float f = 0.0f;
		static int counter = 0;

		ImGui::Begin("Hello, world!");                          // Create a window called "Hello, world!" and append into it.

		ImGui::Text("This is some useful text.");               // Display some text (you can use a format strings too)
		ImGui::Checkbox("Demo Window", &showDemo);      // Edit bools storing our window open/close state
		ImGui::Checkbox("Another Window", &showOther);

		ImGui::SliderFloat("float", &f, 0.0f, 1.0f);            // Edit 1 float using a slider from 0.0f to 1.0f

		if (ImGui::Button("Button"))                            // Buttons return true when clicked (most widgets return true when edited/activated)
			counter++;
		ImGui::SameLine();
		ImGui::Text("counter = %d", counter);

		ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
		ImGui::End();
	}

	// 3. Show another simple window.
	if (showOther)
	{
		ImGui::Begin("Another Window", &showOther);   // Pass a pointer to our bool variable (the window will have a closing button that will clear the bool when clicked)
		ImGui::Text("Hello from another window!");
		if (ImGui::Button("Close Me"))
			showOther = false;
		ImGui::End();
	}
}
