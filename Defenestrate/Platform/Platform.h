#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include <chrono>

#define DFS_PLATFORM Defenestrate::Core::serviceLocator.Get<Defenestrate::Platform>()

namespace Defenestrate
{
	using WindowHandle = uint32_t;

	struct WindowDesc
	{
		std::string title;
		int2 dimensions;
	};

	class Platform
	{
		using Clock = std::chrono::steady_clock;
		friend class Core;
	public:
		Platform() = default;
		DISABLE_COPY_MOVE(Platform)
		~Platform() = default;

		enum class OS
		{
			None = 0,
			Windows = 1,
			Linux = 2,
			Mac = 3,
		};

	protected:
		/// <summary>
		/// Initialise the Platform.
		/// </summary>
		virtual bool Init(const EngineConfig& conf) = 0;
		/// <summary>
		/// Shut down the Platform.
		/// </summary>
		virtual void Shutdown() = 0;
		/// <summary>
		/// Updates the different parts of the platform each frame.
		/// </summary>
		virtual void Update() = 0;
		/// <summary>
		/// Polls and handle system events each frame.
		/// </summary>
		virtual void PollEvents() = 0;
	public:
		/// <summary>
		/// Sets the function that should be called as a window moved.
		/// Typically a rendering related function.
		/// </summary>
		/// <param name="func">Callback.</param>
		virtual void SetOnWindowMoveCallback(std::function<void()> func) = 0;
		/// <summary>
		/// Used for updating functions at a variable timestep.
		/// </summary>
		/// <returns>Change in time since function was last called</returns>
		virtual float GetDeltaTime() = 0;
		/// <summary>
		/// Calculates delta time.
		/// </summary>
		/// <returns></returns>
		virtual void CalculateDeltaTime() = 0;
		/// <summary>
		/// Used for updating functions at a fixed timestep.
		/// </summary>
		/// <returns>Fixed timestep defined in EngineConfig</returns>
		virtual float GetFixedTimestep() = 0;
		/// <summary>
		/// Checks if the elapsed time since the last fixed update is >= the fixed timestep
		/// </summary>
		/// <returns>True if time for a fixed update</returns>
		virtual bool ShouldDoFixedStep() = 0;
		/// <summary>
		/// Gets the pixel size of the primary display.
		/// </summary>
		/// <returns>Monitor dimensions in px</returns>
		virtual uint2 GetDesktopSize() = 0;
		/// <summary>
		/// Gets the aspect ratio of the primary display.
		/// </summary>
		/// <returns>Aspect ratio.</returns>
		virtual float GetDesktopAspectRatio() = 0;
		/// <summary>
		/// Frames per second.
		/// </summary>
		/// <returns>FPS</returns>
		virtual float GetFPS() = 0;
	protected: // OS and creatiion
		static OS os;
		/// <summary>
		/// Set the platform that should be created.
		/// </summary>
		/// <param name="o">OS enum for the current OS</param>
		static void SetOS(OS o);
		/// <summary>
		/// Create a platform based on the selected OS
		/// </summary>
		/// <returns>The correct platform for the current OS</returns>
		static std::shared_ptr<Platform> CreatePlatform();
	public:
		/// <summary>
		/// Query the current OS platform selected.
		/// </summary>
		/// <returns>OS enum</returns>
		static OS GetOS();
	public: // Window management
		/// <summary>
		/// Creates a new window.
		/// </summary>
		/// <param name="desc">Parameters to define the window</param>
		/// <returns>A handle to request window changes with</returns>
		virtual WindowHandle MakeWindow(const WindowDesc& desc) = 0;
		/// <summary>
		/// Deletes the given window.
		/// </summary>
		/// <param name="handle">The window to delete</param>
		virtual void DeleteWindow(const WindowHandle& handle) = 0;
		/// <summary>
		/// Moves the window by a given delta.
		/// </summary>
		/// <param name="handle">The window to move</param>
		/// <param name="dir">Delta the window should move</param>
		virtual void MoveWindow(const WindowHandle& handle, const int2& dir) = 0;
		/// <summary>
		/// Moves the window to a specific position.
		/// </summary>
		/// <param name="handle">The window to move</param>
		/// <param name="pos">Position to move window to</param>
		virtual void MoveWindowTo(const WindowHandle& handle, const int2& pos) = 0;
		/// <summary>
		/// Gets the coordinate of the window in desktop space.
		/// </summary>
		/// <param name="handle">The window</param>
		/// <returns>Desktop Coordinates</returns>
		virtual int2 GetWindowPos(const WindowHandle& handle) = 0;
		/// <summary>
		/// Returns the appropriate platform specific window handle from the given handle.
		/// </summary>
		/// <param name="handle">The window to get the raw handle of</param>
		/// <returns>Type erased raw handle</returns>
		virtual void* GetWindowRawHandle(const WindowHandle& handle) = 0;
		/// <summary>
		/// Converts world coordinates to desktop coordinates.
		/// </summary>
		/// <param name="world">World Coord.</param>
		/// <param name="view">View matrix</param>
		/// <param name="proj">Projection matrix</param>
		/// <param name="handle">Window handle</param>
		/// <returns>Coordinates in desktop space.</returns>
		virtual uint2 WorldToDesktopCoords(const float3& world, const matrix& view, const matrix& proj) = 0;
		/// <summary>
		/// Converts desktop coordinates to world coordinates.
		/// </summary>
		/// <param name="desktop">Desktop Coord.</param>
		/// <param name="view">View matrix</param>
		/// <param name="proj">Projection matrix</param>
		/// <param name="handle">Window handle</param>
		/// <returns>Coordinates in world space.</returns>
		virtual float2 DesktopToWorldCoords(const float2& desktop, const matrix& view, const matrix& proj) = 0;
	public: // events
		/// <summary>
		/// Subscribe a function with no return value to the system event pump.
		/// Takes in a type erased system event.
		/// </summary>
		/// <param name="func">Function to call.</param>
		virtual void SubscribeToSytemEvents(std::function<void(void*)> func) = 0;
	};
}