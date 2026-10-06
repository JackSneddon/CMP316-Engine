#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include <chrono>

namespace Defenestrate
{
	using WindowHandle = uint32_t;

	struct WindowDesc
	{
		char* title;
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

	protected:
		/// <summary>
		/// Initialise the Platform.
		/// </summary>
		virtual bool Init(const EngineConfig& conf) = 0;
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
		/// Used for updating functions at a variable timestep.
		/// </summary>
		/// <returns>Change in time since function was last called</returns>
		virtual float GetDeltaTime() = 0;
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
	protected:
		//struct Impl;
		//std::unique_ptr<Impl> impl;
		//bool init = false;
	public: // Window management
		/// <summary>
		/// Creates a new window.
		/// </summary>
		/// <param name="desc">Parameters to define the window</param>
		/// <returns>A handle to request window changes with</returns>
		virtual WindowHandle CreateWindow(const WindowDesc& desc) = 0;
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
		/// Returns the appropriate platform specific window handle from the given handle.
		/// </summary>
		/// <param name="handle">The window to get the raw handle of</param>
		/// <returns>Type erased raw handle</returns>
		virtual void* GetWindowRawHandle(const WindowHandle& handle) = 0;
	};
}