#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/Platform/Platform.h"
#include "Defenestrate/Core/ServiceLocator.h"
#include <Defenestrate/Subsystems/GUI/GUI.h>
#include "Defenestrate/Subsystems/ResourceManager/ResourceManager.h"
#include "Defenestrate/Subsystems/Input/Input.h"
#include "Defenestrate/Subsystems/Physics/PhysicsSystem.h"
#include "Defenestrate/Subsystems/EntityManagement/SceneManager.h"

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

		int Run();
	private:

		void Init();
		void Frame();
		// draws the most minimal frame for performance
		void MinimalFrame();
		void Shutdown();

	private:
		bool running = false;

		std::shared_ptr<Platform> platform;
		std::shared_ptr<GUI> gui;
		std::shared_ptr<ResourceManager> resourceManager;
		std::shared_ptr<Input> input;
		std::shared_ptr<PhysicsSystem> physics;
		std::shared_ptr<SceneManager> sceneManager;

		std::unique_ptr<App> app;

	public:
		static ServiceLocator serviceLocator;
	};


	// for entrypoint to start the engine
	Defenestrate::Core* MakeCore(App* app);
}