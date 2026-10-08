#include "Core.h"
#include "Defenestrate/Application/App.h"
#include "Defenestrate/Platform/PlatformWindows.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/RendererBackend_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"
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
				platform->PollEvents();
				platform->Update();

				app->OnTick(platform->GetDeltaTime());
				while (platform->ShouldDoFixedStep() && running) // multiple physics ticks could happen per loop
				{
					app->OnPhysicsTick(platform->GetFixedTimestep());
				}
				app->OnRender();
				renderer->Clear(float4(0.5f, 1.f, 1.f, 1.f));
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

		DFS_INFO("Defenestrate shut down. Good bye.");
		return result;
	}


	void Core::Init()
	{
		//Test all prints
		DFS_FATAL("Fatal Test: %s | %f", __FILE__, __LINE__);
		DFS_ERROR("Error Test: %s | %f", __FILE__, __LINE__);
		DFS_WARN("Warn Test: %s | %f", __FILE__, __LINE__);
		DFS_INFO("Info Test: %s | %f", __FILE__, __LINE__);
		DFS_DEBUG("Debug Test: %s | %f", __FILE__, __LINE__);
		DFS_TRACE("Trace Test: %s | %f", __FILE__, __LINE__);

		DFS_INFO("Core Initialising...")


			// CREATE ALL SYSTEMS HERE
#ifdef _WIN32
		Platform::SetOS(Platform::OS::Windows);
		RendererBackend::SetAPI(RendererBackend::API::DX12);
#endif // _WIN32

		platform = Platform::CreatePlatform();
		renderer = RendererBackend::Create();
		RenderCommand::Init(renderer);

		// INIT ALL SYSTEMS HERE
		DFS_ASSERT(platform->Init(app->GetConfig()));
		renderer->Init(platform);

		// REGISTER ALL SERVICES HERE
		serviceLocator.Register<Platform>(platform);
		serviceLocator.Register<RendererBackend>(renderer);

		DFS_INFO("Core initialised succesfully.")
	}
	void Core::Shutdown()
	{
	}
}