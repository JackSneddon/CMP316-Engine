#pragma once
#include <Defenestrate/macros.h>
#include <Defenestrate/types.h>

namespace Defenestrate
{


	class App
	{
	public:
		App(const EngineConfig& conf);
		DISABLE_COPY_MOVE(App)
		~App() = default;
		
		void Run();
	};



	// Used for making the app from the entrpoint
	App* MakeApp(int argc, char** argv);
}