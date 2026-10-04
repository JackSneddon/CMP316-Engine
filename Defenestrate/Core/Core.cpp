#include "Core.h"
#include "Defenestrate/Application/App.h"
#include "Defenestrate/Platform/PlatformWindows.h"
Defenestrate::ServiceLocator Defenestrate::Core::serviceLocator = {};



namespace Defenestrate
{
	Core::Core(App* app)
	{
		// THIS IS ESSENTIALLY THE CORES INIT FUNCTION
		// CREATE AND INIT ALL SYSTEMS IN THE CORRECT ORDER
		DFS_INFO("Core Initialising...")
		this->app.reset(app);

		// CREATE ALL SYSTEMS HERE
#ifdef _WIN32
		platform = std::make_shared<PlatformWindows>();
#endif // _WIN32

		// INIT ALL SYSTEMS HERE
		DFS_ASSERT(platform->Init(app->GetConfig()));

		// REGISTER ALL SERVICES HERE
		serviceLocator.Register<Platform>(platform);

		DFS_INFO("Core initialised succesfully.")
	}


	void Core::Run()
	{
		if (running) return; // do not run the engine more than once please
		running = true;

		try
		{
			app->StartApp();
			while (running)
			{
				app->OnTick(platform->GetDeltaTime());
				while (platform->ShouldDoFixedStep() && running) // multiple physics ticks could happen per loop
				{
					app->OnPhysicsTick(platform->GetFixedTimestep());
				}
				app->OnRender();
			}
		}
		catch (const std::exception& e) { std::fprintf(stderr, "Failed to run engine: %s\n", e.what()); }
	}


	void Core::Init()
	{
	}
	void Core::Shutdown()
	{
	}
}