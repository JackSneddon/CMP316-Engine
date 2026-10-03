#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/Platform/Platform.h"
#include <memory>

namespace Defenestrate
{
	class App; //forward decl

	class Core
	{
	public:
		Core(App* app);
		DISABLE_COPY_MOVE(Core)
		~Core() = default;

		void Run();
	private:

		void Init();

		void Shutdown();

	private:
		bool running = false;

		std::unique_ptr<Platform> platform;
		std::unique_ptr<App> app;
	};


	// for entrypoint to start the engine
	Defenestrate::Core* MakeCore(App* app);
}