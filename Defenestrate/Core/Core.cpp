#include "Core.h"
#include "Defenestrate/Application/App.h"
#include "Defenestrate/Platform/PlatformWindows.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/RendererBackend_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"
#include "Defenestrate/Subsystems/ResourceManager/TextureSubManager.h"
#include "Defenestrate/Subsystems/ResourceManager/ShaderBlobSubManager.h"
#include "Defenestrate/Subsystems/Physics/B2DImpl/PhysicsSystem_B2D.h"
Defenestrate::ServiceLocator Defenestrate::Core::serviceLocator = {};



namespace Defenestrate
{
	Core::Core(App* app)
	{

		this->app.reset(app);
		Init();
	}


	int Core::Run()
	{
		if (running) return -1; // do not run the engine more than once please
		running = true;
		int result = 0;

		try
		{
			DFS_INFO("Starting app...");
			app->StartApp();
			DFS_INFO("App started succesfully! Starting game loop.");
			while (running)
			{
				Frame();
			}
		}
		catch (const std::exception& e) { DFS_FATAL("Failed to run engine: %s\n", e.what()); result = 1; }

		try {
			DFS_INFO("Closing App...");
			app->CloseApp();
			DFS_INFO("App closed succesfully!");

			DFS_INFO("Engine shutting down...");
			Shutdown();
			DFS_INFO("Engine shut down succesfully!")
		}
		catch (const std::exception& e)
		{
			DFS_FATAL("Application or Engine failed to stop correctly: %s\n", e.what());
			result = 1;
		}

		return result;
	}

	void Core::Frame()
	{
		platform->PollEvents();
		platform->Update();
		sceneManager->RunScheduledLists();

		app->OnTick(platform->GetDeltaTime());
		while (platform->ShouldDoFixedStep() && running) // multiple physics ticks could happen per loop
		{
			app->OnPhysicsTick(platform->GetFixedTimestep());
		}
		app->OnRender();

		gui->BeginUI();
		app->OnDrawUI();
		gui->EndUI();

		running = app->isRunning;
	}

	void Core::MinimalFrame()
	{
		/*return;
		platform->Update();*/
		sceneManager->RunScheduledLists();

		app->OnWindowMoved();
		
		auto dt = platform->GetDeltaTime();
		while (platform->ShouldDoFixedStep() && running) // tick the whole game at physics rate, to try help performance
		{
			app->OnTick(dt);
			app->OnPhysicsTick(platform->GetFixedTimestep());
			app->OnRender();

			//gui->BeginUI();
			//app->OnDrawUI();
			//gui->EndUI();
		}

		running = app->isRunning;
	}


	void Core::Init()
	{
		//Test all prints
		DFS_FATAL("Fatal Test: %s | %i", __FILE__, __LINE__);
		DFS_ERROR("Error Test: %s | %i", __FILE__, __LINE__);
		DFS_WARN("Warn Test: %s | %i", __FILE__, __LINE__);
		DFS_INFO("Info Test: %s | %i", __FILE__, __LINE__);
		DFS_DEBUG("Debug Test: %s | %i", __FILE__, __LINE__);
		DFS_TRACE("Trace Test: %s | %i", __FILE__, __LINE__);

		DFS_INFO("Core Initialising...")


			// CREATE ALL SYSTEMS HERE
#ifdef _WIN32
		Platform::SetOS(Platform::OS::Windows);
		RendererBackend::SetAPI(RendererBackend::API::DX12);
#endif // _WIN32
		PhysicsSystem::SetAPI(PhysicsSystem::API::Box2D);

		platform = Platform::CreatePlatform();
		input = std::make_shared<Input>();
		auto renderBackend = RendererBackend::Create();
		resourceManager = std::make_shared<ResourceManager>();
		gui = std::make_shared<GUI>();
		physics = PhysicsSystem::Create();
		sceneManager = std::make_shared<SceneManager>();

		// INIT ALL SYSTEMS HERE
		//platform
		DFS_ASSERT(platform->Init(app->GetConfig())); platform->SetOnWindowMoveCallback([&]() {MinimalFrame(); });
		serviceLocator.Register<Platform>(platform);

		// input
		input->Init();
		serviceLocator.Register<Input>(input);

		// resource manager
		resourceManager->Init(); resourceManager->MountSHARD(app->GetConfig().SHARDFile);
		serviceLocator.Register<ResourceManager>(resourceManager);

		//gui
		gui->Init(app->GetConfig());
		gui->SubscribeToEvents(platform);
		serviceLocator.Register<GUI>(gui);

		// rendering backend
		renderBackend->Init(platform);
		RenderCommand::Init(renderBackend);

		// physics system
		physics->Init(app->GetConfig());
		serviceLocator.Register<PhysicsSystem>(physics);

		// scene manager
		sceneManager->Init();
		serviceLocator.Register<SceneManager>(sceneManager);

		// CREATE ALL SUB-MANAGERS FOR RESOURCE MANAGER HERE
		resourceManager->RegisterSubManager<TextureSubManager, Texture>(TextureSubManager::CreateManager());
		resourceManager->RegisterSubManager<ShaderBlobSubManager, ShaderBlob>(std::make_shared<ShaderBlobSubManager>());


		DFS_INFO("Core initialised succesfully.")
	}

	void Core::Shutdown()
	{
		DFS_INFO("Core shutting down...");

		// shut down systems in reverse order of init
		sceneManager->Shutdown();
		physics->ShutDown();
		RenderCommand::ShutDown();
		gui->Shutdown();
		resourceManager->ShutDown();
		input->Shutdown();
		platform->Shutdown();


		DFS_INFO("Core shut down succesfully.");
		DFS_INFO("Defenestrate shut down. Good bye.");
	}
}