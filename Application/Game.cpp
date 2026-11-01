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
	pipelineDesc.SetVertexShader("vs_vert");
	pipelineDesc.SetPixelShader("ps_pix");

	pipelineState = Defenestrate::PipelineState::MakePipeline(pipelineDesc, Defenestrate::ShaderInputLayout::MakeInputLayout(shaderLayout));



	// create a swap chain for each window
/*	swapChains.resize(3 + rand()%5);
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
*/
	auto platform = Defenestrate::Core::serviceLocator.Get< Defenestrate::Platform>();
	uint2 monitorDim = platform->GetDesktopSize();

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

	float viewWidth = 50.f * platform->GetDesktopAspectRatio();
	float viewHeight = 50.f;
	frameData.projection = glm::orthoLH_ZO(-viewWidth*0.5f, viewWidth*0.5f, -viewHeight*0.5f, viewHeight*0.5f, 1000.f, 0.01f);
	frameData.view = glm::lookAtLH(glm::vec3(0, 0, -10), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	// create default texture
	auto resourceManager = Defenestrate::Core::serviceLocator.Get<Defenestrate::ResourceManager>();
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("frog", "Textures/default.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("ant", "Textures/antIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("caterpillar", "Textures/caterpillarIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("cicada", "Textures/cicadaIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("earwig", "Textures/earwigIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("jewelWaps", "Textures/jewelWaspIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("mantis", "Textures/mantisIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("mudDauber", "Textures/mudDauberIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("slater", "Textures/slaterIcon.png"));
	textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("stickInsect", "Textures/stickInsectIcon.png"));

	scene.SetEntityCap(maxInstances);
	scene.MakeBucket<Rendered>();
	scene.MakeBucket<Transform>();
	scene.MakeBucket<WindowRep>();
	scene.MakeBucket<Moveable>();

	CreateInstances();

	scene.OnStart();
}

void Game::CloseApp()
{
	scene.OnExit();
}

void Game::OnTick(const float& dt)
{
	scene.RunScheduledLists();
	scene.OnTick(dt);
}

void Game::OnWindowMoved()
{
	scene.OnWindowMoved();
}

void Game::OnPhysicsTick(const float& ft)
{
	scene.OnPhysicsTick(ft);
}

void Game::OnRender()
{
	// first call behaviours
	scene.OnRender();

	// now draw everything
	Defenestrate::RenderCommand::BeginFrame();
	pipelineState->Bind();

	Defenestrate::RenderCommand::SetSceneTarget(sceneTarget);
	Defenestrate::RenderCommand::Clear(float4(0.5f, 1.f, 1.f, 1.f));

	instanceDataBuffer->Bind();
	frameDataBuffer->Bind();

	instanceCount = 0;
	instanceDataBuffer->SetData(instanceBufferSize, 0, [&](void* dest) {
		for (auto& [handle, behaviour] : scene.GetBucket<Rendered>())
		{
			if (instanceCount >= maxInstances) return;

			const InstanceData& inst = behaviour->GetData();
			static_cast<InstanceData*>(dest)[instanceCount].transform = inst.transform;
			static_cast<InstanceData*>(dest)[instanceCount].colour = inst.colour;
			static_cast<InstanceData*>(dest)[instanceCount].textureID = inst.textureID;

			instanceCount++;
		}
		});
	frameDataBuffer->SetData(&frameData, frameDataBufferSize, 0);

	Defenestrate::RenderCommand::DrawInstanced(6,instanceCount,0,0); 

	for (auto& [handle, behaviour] : scene.GetBucket<WindowRep>())
	{
		Defenestrate::RenderCommand::CopySceneCutout(behaviour->GetSwap(), sceneTarget);
	}
	Defenestrate::RenderCommand::EndFrame();
}

void Game::OnDrawUI()
{
	scene.OnDrawUI();
	auto platform = Defenestrate::Core::serviceLocator.Get< Defenestrate::Platform>();

	ImGui::Begin("Edit instances");
	ImGui::Text(("FPS: " + std::to_string(platform->GetFPS())).c_str());
	/*if (ImGui::Button("Make new instances"))
	{
		CreateInstances();
	}*/
	if (ImGui::Button("Close game"))
	{
		StopApp();
	}
	ImGui::End();

	std::vector<const char*> textureNames;
	auto resourceManager = Defenestrate::Core::serviceLocator.Get<Defenestrate::ResourceManager>();
	textureNames.push_back("MissingTexture");
	for (auto& handle : textureHandles)
	{
		textureNames.push_back(resourceManager->NameOf<Defenestrate::Texture>(handle));
	}

	ImGui::Begin("Instances");
	for(auto& [handle, behaviour] : scene.GetBucket<Rendered>())
	{
		auto instance = behaviour->GetData();
		char title[32];
		snprintf(title, sizeof(title), "Edit Instance %d", (int)handle.owner);
		ImGui::PushID(handle.owner);

		if (ImGui::CollapsingHeader(title))
		{
			ImGui::SeparatorText("Rendered");

			ImGui::ColorPicker4("Colour", (float*)&instance.colour);


			int t = instance.textureID;
			ImGui::ListBox("Texture", &t, textureNames.data(), textureNames.size());
			instance.textureID = t;

			behaviour->SetColour(instance.colour);
			behaviour->SetTexture(instance.textureID);

			ImGui::SeparatorText("Transform");
			Defenestrate::Entity e; e.id = handle.owner;
			auto transform = scene.GetBehaviour<Transform>(e);
			float angle = transform().AsEulerZ();

			ImGui::DragFloat3("Position", (float*)&transform().Translation());
			ImGui::DragFloat3("Scale", (float*)&transform().Scale());
			ImGui::SliderAngle("Angle", &angle);

			transform().SetEulerZ(angle);

			ImGui::SeparatorText("General");

			if (ImGui::Button("Delete Instance"))
			{
				scene.Destroy(e);
			}
		}

		ImGui::PopID();
	}
	ImGui::End();
}

void Game::CreateInstances()
{
	auto resourceManager = Defenestrate::Core::serviceLocator.Get<Defenestrate::ResourceManager>();
	auto platform = Defenestrate::Core::serviceLocator.Get< Defenestrate::Platform>();

	//srand(8);

	// make some windows
	size_t i = 0;
	size_t w = 0;
	std::vector<Behaviour<WindowRep>> windows;
	for(i;i<2;i++)
	{
		auto [entity, behaviours] = scene.SpawnEntity<Transform, WindowRep>();
		auto [transform, window] = behaviours;

		transform().Scale() = float3(1.f, 1.f, 1.f);
		transform().SetEulerAngles(0.f, 0.f, 0.f);
		window() = WindowRep(uint2(200 + rand() % 500, 200 + rand() % 500));
		window().SetFrame(&frameData);
		window().SetTransform(transform);

		windows.push_back(window);
	}

	for (i; i < maxInstances; i++)
	{
		auto [entity, behaviours] = scene.SpawnEntity<Transform, Rendered>();
		auto [transform, rendered] = behaviours;

		transform().Translation() = { float3((rand() % 15) - 7.5, (rand() % 15) - 7.5, 0.f) };
		transform().SetEulerZ(float(rand() % 360));
		transform().Scale() = float3((float)(rand() % 3) + 1.f);

		if (i % 4 == 0)
		{
			transform().SetParent(windows[w++]().GetTransform());
			transform().Scale() = float3(5.f, 5.f, 5.f);
			transform().Translation() = float3();
		}

		InstanceData data = {};
		data.textureID = resourceManager->Get<Defenestrate::Texture>(textureHandles[i % textureHandles.size()])->heapIndex;

		data.colour = float4((rand() % 255), (rand() % 255), (rand() % 255), 1.f);
		data.colour.r /= 255.f;
		data.colour.g /= 255.f;
		data.colour.b /= 255.f;

		data.transform = transform().Matrix();

		rendered().SetData(data);
		rendered().SetTransform(transform);

		if (i == 2)
		{
			auto move = scene.AddBehaviour<Moveable>(entity);
			move() = Moveable(transform);
			move().frameData = &frameData;
			move().OnLoad();
		}
	}
}
