#include "Core.h"
#include "Defenestrate/Application/App.h"
#include "Defenestrate/Platform/PlatformWindows.h"

namespace Defenestrate
{
	Core::Core(App* app)
	{
		// THIS IS ESSENTIALLY THE CORES INIT FUNCTION
		// CREATE AND INIT ALL SYSTEMS IN THE CORRECT ORDER

		this->app.reset(app);

		// CREATE ALL SYSTEMS HERE
#ifdef _WIN32
		platform = std::make_unique<PlatformWindows>();
#endif // _WIN32

		// INIT ALL SYSTEMS HERE
		platform->Init(app->GetConfig());
	}


	void Core::Run()
	{
		if (running) return; // do not run the engine more than once please
		running = true;

		app->StartApp();
		while (running)
		{
			app->OnTick();
			app->OnPhysicsTick();
			app->OnRender();
		}
	}


	void Core::Init()
	{
	}
	void Core::Shutdown()
	{
	}
}