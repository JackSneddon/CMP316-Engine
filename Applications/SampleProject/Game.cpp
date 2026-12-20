#include "Game.h"

Game::Game(const Defenestrate::EngineConfig& conf) : App(conf)
{
	// do something special here :)
}

void Game::StartApp()
{
	App::StartApp();
	srand(time(0));

	// fetch engine subsystems
	physics = DFS_PHYSICS;
	platform = DFS_PLATFORM;

	// create all the rendering resources
	CreateRenderer();

	// load texures manually...
	{
		auto resourceManager = DFS_RESOURCE_MAN;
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
		textureHandles.push_back(resourceManager->Load<Defenestrate::Texture>("Asteroid", "Textures/Asteroid.png"));
	}
	// or load textures programatically!
	{
		for (auto& file : DFS_RESOURCE_MAN->GetVFS()->GetItemsOfTypeInSubdir("Textures/jpegs", "jpeg"))
		{
			textureHandles.push_back(DFS_RESOURCE_MAN->Load<Defenestrate::Texture>(file,file));
		}
	}

	// set the max number of entities a scene can hold, for memory allocation
	DFS_SCENE->SetEntityCap(maxInstances);
	// register your behaviours
	RegisterBehaviours< Transform, Rendered, WindowRep, Camera, PhysicsBody, DummyBehaviour, BallSpawner, IntroSplasher, Tag, Player, Asteroid, AsteroidMan>();
	
	// load main scene if not editor
	if (config.isEditor)
	{
		editor.OnBegin();
	}
	else
	{
		DFS_SCENE_MAN->LoadSceneImmediate("Scenes/splash.scene");
	}

}

template<class... T>
void Game::RegisterBehaviours()
{
	DFS_SCENE->MakeBuckets<T...>();
	if (config.isEditor)
	{
		editor.RegisterDefaultAdders<T...>();
	}
	DFS_SCENE_MAN->GetSerializer()->RegisterBehaviours<T...>();
}

void Game::CloseApp()
{
	DFS_SCENE->OnExit();
}

void Game::OnTick(const float& dt)
{
	DFS_SCENE->RunScheduledLists();

	if (config.isEditor && editor.DenyUpdates()) return;
	DFS_SCENE->OnTick(dt);
}

void Game::OnWindowMoved()
{
	DFS_SCENE->OnWindowMoved();
}

void Game::OnPhysicsTick(const float& ft)
{
	if (config.isEditor && editor.DenyUpdates()) return;
	physics->Step(platform->GetFixedTimestep());
	DFS_SCENE->OnPhysicsTick(ft);
}

void Game::OnRender()
{
	// first call behaviours
	DFS_SCENE->OnRender();

	// now draw everything
	Defenestrate::RenderCommand::BeginFrame();
	pipelineState->Bind();

	Defenestrate::RenderCommand::SetSceneTarget(sceneTarget);
	Defenestrate::RenderCommand::Clear(float4(0.f,0.f,0.f,1.f));

	instanceDataBuffer->Bind();
	frameDataBuffer->Bind();

	instanceCount = 0;
	instanceDataBuffer->SetData(instanceBufferSize, 0, [&](void* dest) {
		for (auto& [handle, behaviour] : DFS_SCENE->GetBucket<Rendered>())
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
	for (auto& [h, b] : DFS_SCENE->GetBucket<Camera>())
	{
		frameData.projection = b->projection;
		frameData.view = b->view;
		frameDataBuffer->SetData(&frameData, frameDataBufferSize, 0);
		break;
	}

	// draw opaque
	Defenestrate::RenderCommand::DrawInstanced(6,instanceCount,0,0); 

	// draw transparent
	instanceDataBuffer->SetData(instanceBufferSize, 0, [&](void* dest) {
		for (auto& [handle, behaviour] : DFS_SCENE->GetBucket<Rendered>())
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

	int swaps = 0;
	for (auto& [handle, behaviour] : DFS_SCENE->GetBucket<WindowRep>())
	{
		swaps++;
		Defenestrate::RenderCommand::CopySceneCutout(behaviour->GetSwap(), sceneTarget);
		if (swaps > 6) // you can only write to 8 swapchains per command buffer. restart early
		{
			Defenestrate::RenderCommand::EndFrame();
			Defenestrate::RenderCommand::BeginFrame();
			pipelineState->Bind();

			Defenestrate::RenderCommand::SetSceneTarget(sceneTarget);
			Defenestrate::RenderCommand::Clear(float4(0.f, 0.f, 0.f, 1.f));

			instanceDataBuffer->Bind();
			frameDataBuffer->Bind();
		}
	}
	Defenestrate::RenderCommand::EndFrame();
}

void Game::OnDrawUI()
{
	DFS_SCENE->OnDrawUI();

	if (config.isEditor) editor.DrawEditorUI();
}

void Game::CreateRenderer()
{
	// what kind of buffers/samplers will this pipeline state have access to?
	Defenestrate::InputLayoutDescription shaderLayout = {};
	shaderLayout.AddRootConstant(1, 0);
	shaderLayout.AddSRV(0);
	shaderLayout.AddCBV(1);
	shaderLayout.AddStaticSampler(0, false, Defenestrate::TextureAddressMode::WRAP);

	// describe a new rendering pipeline, shaders, blending, rasterizer, etc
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

	// create pipeline state
	pipelineState = Defenestrate::PipelineState::MakePipeline(pipelineDesc, Defenestrate::ShaderInputLayout::MakeInputLayout(shaderLayout));

	uint2 monitorDim = platform->GetDesktopSize();

	// create offscreen buffer that the scene gets rendered to
	Defenestrate::FrameBufferSpec fbSpec = {};
	fbSpec.swapchainTarget = true;
	fbSpec.dimensions = monitorDim;
	fbSpec.sampleCount = 3;
	fbSpec.hasDSV = true;
	sceneTarget = Defenestrate::FrameBuffer::CreateBuffer(fbSpec);
	sceneTarget->CreateOffscreenRenderTargets(monitorDim);

	// create the structured buffer for instance data
	instanceBufferSize = ROUNDUP(instanceBufferSize, 65536);
	instanceDataBuffer = Defenestrate::UniformBuffer::CreateUBuffer(instanceBufferSize, 1, Defenestrate::UniformBuffer::BufferType::ShaderResource);

	// create the constant buffer for frame data
	frameDataBufferSize = ROUNDUP(sizeof(FrameData), 256);
	frameDataBuffer = Defenestrate::UniformBuffer::CreateUBuffer(frameDataBufferSize, 2, Defenestrate::UniformBuffer::BufferType::ConstantBuffer);
}
