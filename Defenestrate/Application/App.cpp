#include "App.h"
namespace Defenestrate
{
	App::App(const EngineConfig& conf)
	{
		// configure the application / engine using this fun config!
		config = conf;
	}

	void App::StartApp()
	{
		isRunning = true;
	}
}