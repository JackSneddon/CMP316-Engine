#include "Core.h"
#include "Defenestrate/Application/App.h"

namespace Defenestrate
{
	Core::Core(App* app)
	{
		
		this->app.reset(app);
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