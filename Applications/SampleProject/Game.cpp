#include "Game.h"

Game::Game(const Defenestrate::EngineConfig& conf) : App(conf)
{
	// do something special here :)
}

void Game::StartApp()
{
	App::StartApp();
	srand(time(0));

	physics = Defenestrate::Core::serviceLocator.Get< Defenestrate::PhysicsSystem>();


	Defenestrate::InputLayoutDescription shaderLayout = {};
	shaderLayout.AddRootConstant(1, 0);
	shaderLayout.AddSRV(0);
	shaderLayout.AddCBV(1);
	shaderLayout.AddStaticSampler(0, false, Defenestrate::TextureAddressMode::WRAP);
	
	Defenestrate::PipelineDescription pipelineDesc = {}; // use default values
	pipelineDesc.SetVertexShader("vs_vert");
	pipelineDesc.SetPixelShader("ps_pix");
	pipelineDesc.blendDesc.blendEnabled = true;
	pipelineDesc.blendDesc.sourceBlend = Defenestrate::Blend::SRC_ALPHA;
	pipelineDesc.blendDesc.destinationBlend = Defenestrate::Blend::INV_SRC_ALPHA;
	pipelineDesc.blendDesc.blendOperation = Defenestrate::Operation::ADD;
	pipelineDesc.blendDesc.sourceBlendAlpha = Defenestrate::Blend::ONE;
	pipelineDesc.blendDesc.destinationBlendAlpha = Defenestrate::Blend::INV_SRC_ALPHA;
	pipelineDesc.blendDesc.blendOperationAlpha = Defenestrate::Operation::ADD;

	pipelineState = Defenestrate::PipelineState::MakePipeline(pipelineDesc, Defenestrate::ShaderInputLayout::MakeInputLayout(shaderLayout));



	// create a swap chain for each window
	platform = Defenestrate::Core::serviceLocator.Get< Defenestrate::Platform>();
	uint2 monitorDim = platform->GetDesktopSize();

	// create offscreen buffer
	Defenestrate::FrameBufferSpec fbSpec = {};
	fbSpec.swapchainTarget = true;
	fbSpec.dimensions = monitorDim;
	fbSpec.sampleCount = 3;
	fbSpec.hasDSV = true;
	sceneTarget = Defenestrate::FrameBuffer::CreateBuffer(fbSpec);
	sceneTarget->CreateOffscreenRenderTargets(monitorDim);

	instanceBufferSize = ROUNDUP(instanceBufferSize, 65536);
	instanceDataBuffer = Defenestrate::UniformBuffer::CreateUBuffer(instanceBufferSize, 1, Defenestrate::UniformBuffer::BufferType::ShaderResource);

	frameDataBufferSize = ROUNDUP(sizeof(FrameData), 256);
	frameDataBuffer = Defenestrate::UniformBuffer::CreateUBuffer(frameDataBufferSize, 2, Defenestrate::UniformBuffer::BufferType::ConstantBuffer);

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
	scene.MakeBucket<Camera>();
	scene.MakeBucket<PhysicsBody>();
	scene.MakeBucket<Elevator>();

	// reigster editor adders
	if (config.isEditor)
	{
		editor = {};

		editor.RegisterBehaviourAdder<Transform>([&](const Defenestrate::Entity& e, Defenestrate::Scene* scene) -> void {
			auto t = scene->AddBehaviour<Transform>(e);
			});
		editor.RegisterBehaviourAdder<Rendered>([](const Defenestrate::Entity& e, Defenestrate::Scene* scene) -> void{
			auto r = scene->AddBehaviour<Rendered>(e);
			r().SetColour(float4(1.f, 1.f, 1.f, 1.f));
			r().OnLoad();
			});
		editor.RegisterBehaviourAdder<Moveable>([&](const Defenestrate::Entity& e, Defenestrate::Scene* scene) -> void {
			auto m = scene->AddBehaviour<Moveable>(e);
			m().OnLoad();
			});
		editor.RegisterBehaviourAdder<WindowRep>([&](const Defenestrate::Entity& e, Defenestrate::Scene* scene) -> void {
			auto w = scene->AddBehaviour<WindowRep>(e);
			w().SetWindowSize(uint2(200 + rand() % 500, 200 + rand() % 500));
			w().OnLoad();
			});
		editor.RegisterBehaviourAdder<Camera>([&](const Defenestrate::Entity& e, Defenestrate::Scene* scene) -> void {
			auto w = scene->AddBehaviour<Camera>(e);
			w().OnLoad();
			});
		editor.RegisterBehaviourAdder<PhysicsBody>([&](const Defenestrate::Entity& e, Defenestrate::Scene* scene) -> void {
			auto b = scene->AddBehaviour<PhysicsBody>(e);
			b().OnLoad();
			});
		editor.RegisterBehaviourAdder<Elevator>([&](const Defenestrate::Entity& e, Defenestrate::Scene* scene) -> void {
			auto b = scene->AddBehaviour<Elevator>(e);
			b().OnLoad();
			});
	}

	// regiseter (de)serializers
	serializer.RegisterBehaviourSerializer<Moveable>();
	serializer.RegisterBehaviourDeSerializer<Moveable>();
	serializer.RegisterBehaviourSerializer<Transform>();
	serializer.RegisterBehaviourDeSerializer<Transform>();
	serializer.RegisterBehaviourSerializer<Rendered>();
	serializer.RegisterBehaviourDeSerializer<Rendered>();
	serializer.RegisterBehaviourSerializer<WindowRep>();
	serializer.RegisterBehaviourDeSerializer<WindowRep>();
	serializer.RegisterBehaviourSerializer<Camera>();
	serializer.RegisterBehaviourDeSerializer<Camera>();
	serializer.RegisterBehaviourSerializer<PhysicsBody>();
	serializer.RegisterBehaviourDeSerializer<PhysicsBody>();
	serializer.RegisterBehaviourSerializer<Elevator>();
	serializer.RegisterBehaviourDeSerializer<Elevator>();

	SCENE_MAN->LoadSceneImmediate("Scenes/SampleScene.scene");

	editor.OnBegin();
}

void Game::CloseApp()
{
	scene.OnExit();
}

void Game::OnTick(const float& dt)
{
	scene.RunScheduledLists();

	if (config.isEditor && editor.DenyUpdates()) return;
	scene.OnTick(dt);
}

void Game::OnWindowMoved()
{
	scene.OnWindowMoved();
}

void Game::OnPhysicsTick(const float& ft)
{
	if (config.isEditor && editor.DenyUpdates()) return;
	physics->Step(platform->GetFixedTimestep());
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
			if (behaviour->UsesTransparency()) continue; // render transparent objects seperately later

			const InstanceData& inst = behaviour->GetData();
			static_cast<InstanceData*>(dest)[instanceCount].transform = inst.transform;
			static_cast<InstanceData*>(dest)[instanceCount].colour = inst.colour;
			static_cast<InstanceData*>(dest)[instanceCount].textureID = inst.textureID;

			instanceCount++;
		}
		});
	for (auto& [h, b] : scene.GetBucket<Camera>())
	{
		frameDataBuffer->SetData(&b->frameData, frameDataBufferSize, 0);
		break;
	}

	// draw opaque
	Defenestrate::RenderCommand::DrawInstanced(6,instanceCount,0,0); 

	// draw transparent
	instanceDataBuffer->SetData(instanceBufferSize, 0, [&](void* dest) {
		for (auto& [handle, behaviour] : scene.GetBucket<Rendered>())
		{
			if (instanceCount >= maxInstances) return;
			if (!behaviour->UsesTransparency()) continue; // only draw transparent

			const InstanceData& inst = behaviour->GetData();
			static_cast<InstanceData*>(dest)[instanceCount].transform = inst.transform;
			static_cast<InstanceData*>(dest)[instanceCount].colour = inst.colour;
			static_cast<InstanceData*>(dest)[instanceCount].textureID = inst.textureID;

			Defenestrate::RenderCommand::DrawInstanced(6, 1, 0, instanceCount);

			instanceCount++;
		}
		});

	for (auto& [handle, behaviour] : scene.GetBucket<WindowRep>())
	{
		Defenestrate::RenderCommand::CopySceneCutout(behaviour->GetSwap(), sceneTarget);
	}
	Defenestrate::RenderCommand::EndFrame();
}

void Game::OnDrawUI()
{
	scene.OnDrawUI();

	if (config.isEditor) editor.DrawEditorUI();
}
