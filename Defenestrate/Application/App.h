#pragma once
#include <Defenestrate/macros.h>
#include <Defenestrate/types.h>

namespace Defenestrate
{
	class App
	{
		friend class Core; // so only the core can call game functions
	public:
		App(const EngineConfig& conf);
		~App() = default;

	protected:
		/// <summary>
		/// Should only be called by the engine.
		/// Initialises app members.
		/// </summary>
		virtual void StartApp();

		/// <summary>
		/// Runs after the game loop exits.
		/// Implemented by the user so they can insert any code they want to run on game close.
		/// </summary>
		virtual void CloseApp() = 0;

		/// <summary>
		/// Called every frame, runs most game logic.
		/// Update your scene, update your entities, go nuts.
		/// Implemented by user.
		/// </summary>
		virtual void OnTick(const float& dt) = 0;

		/// <summary>
		/// Called as a window moves.
		/// Update window movement critical behaviours here.
		/// Implemented by user.
		/// </summary>
		virtual void OnWindowMoved() = 0;

		/// <summary>
		/// Called at a fixed timestep.
		/// Intended for updating the physics system and allowing entity behaviours to run code at the same rate as physics.
		/// Implemented by user.
		/// </summary>
		virtual void OnPhysicsTick(const float& ft) = 0;

		/// <summary>
		/// Calls all rendering functions.
		/// In charge of updating entities that have end-of-frame code.
		/// Rendering is the FINAL step of this function.
		/// Implemented by user.
		/// </summary>
		virtual void OnRender() = 0;

		/// <summary>
		/// Calls all UI drawing functions.
		/// Put your UI calls in here.
		/// Any objects that have UI calls should also be updated here.
		/// </summary>
		virtual void OnDrawUI() = 0;
	public:

		/// <summary>
		/// TODO: IMPLEMENT THIS
		/// </summary>
		//virtual void ScheduleSceneChange() = 0;

		/// <summary>
		/// Returns the EngineConfig defined by the user.
		/// </summary>
		virtual const EngineConfig& GetConfig() final { return config; };

		/// <summary>
		/// Causes the application run loop to exit.
		/// Stops the game.
		/// </summary>
		static void StopApp(){ isRunning = false; };

	protected:
		inline static bool isRunning = false;
		EngineConfig config;
	};



	// Used for making the app from the entrpoint
	App* MakeApp(int argc, char** argv);
}