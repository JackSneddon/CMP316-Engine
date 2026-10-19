#include "PlatformWindows.h"
#include "Defenestrate/Core/Core.h"
#include <SDL3/SDL.h>

namespace Defenestrate
{
	struct PlatformWindows::Impl
	{
		std::map<WindowHandle, SDL_Window*> windowRegistry;
		std::vector <std::function<void(void*)>> systemEventCallbacks;
	};

	PlatformWindows::PlatformWindows() = default;
	PlatformWindows::~PlatformWindows() = default;

	static bool SDLCALL LiveRedrawWatch(void* userdata, SDL_Event* event)
	{
		if (event->type == SDL_EVENT_WINDOW_EXPOSED)
		{
			(*((std::function<void()>*)userdata))();
		}

		return true;
	}

	bool PlatformWindows::Init(const EngineConfig& conf)
	{
		if (init) return false; //only init once ever
		init = true;

		if(!SDL_Init(SDL_INIT_VIDEO))
		{
			DFS_ERROR("SDL_Init: %s", SDL_GetError())
			return false;
		}

		impl = std::make_unique<Impl>();

		// time stuff
		previousTime = Clock::now();
		fixedStep = conf.physicsTimestep;

		return true;
	}

	void PlatformWindows::Shutdown()
	{
		DFS_INFO("Platform shutting down...");
		if(windowMoveCallback) SDL_RemoveEventWatch(LiveRedrawWatch, &windowMoveCallback);
		for (auto& window : impl->windowRegistry)
		{
			SDL_DestroyWindow(window.second);
		}
		SDL_Quit();

		impl->systemEventCallbacks.clear();
		DFS_INFO("Success!");
	}

	void PlatformWindows::Update()
	{
	}

	void PlatformWindows::PollEvents()
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			// do stuff
			for (auto& callback : impl->systemEventCallbacks) callback(&event);
		}
	}

	void PlatformWindows::SetOnWindowMoveCallback(std::function<void()> func)
	{
		windowMoveCallback = func;
		SDL_AddEventWatch(LiveRedrawWatch, &windowMoveCallback);
	}

	float PlatformWindows::GetDeltaTime()
	{
		auto now = Clock::now();
		double delta = std::chrono::duration<double>(now - previousTime).count();
		previousTime = now;
		timeAccumulator += delta;
		return delta;
	}

	float PlatformWindows::GetFixedTimestep()
	{
		return fixedStep;
	}

	bool PlatformWindows::ShouldDoFixedStep()
	{
		if (timeAccumulator >= fixedStep) { timeAccumulator -= fixedStep; return true; }
		return false;
	}

	uint2 PlatformWindows::GetDesktopSize()
	{
		auto* dm = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
		return uint2(dm->w, dm->h);
	}

	float PlatformWindows::GetDesktopAspectRatio()
	{
		auto d = GetDesktopSize();
		return (float)d.x/(float)d.y;
	}

	WindowHandle PlatformWindows::MakeWindow(const WindowDesc& desc)
	{
		auto* win = SDL_CreateWindow(desc.title, desc.dimensions.x, desc.dimensions.y, 0);
		DFS_ASSERT(win) // if the window doesn't get made then break

		WindowHandle handle = static_cast<WindowHandle>(hasher(std::string(desc.title)));
		impl->windowRegistry[handle] = win;
		return handle;
	}

	void PlatformWindows::DeleteWindow(const WindowHandle& handle)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end()) return;

		SDL_DestroyWindow((*it).second);
		impl->windowRegistry.erase(handle);
	}

	void PlatformWindows::MoveWindow(const WindowHandle& handle, const int2& dir)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end()) return;
		auto* win = (*it).second;

		int2 p = {};
		SDL_GetWindowPosition(win, &p.x, &p.y);
		p += dir;

		SDL_SetWindowPosition(win, p.x,p.y);
	}

	void PlatformWindows::MoveWindowTo(const WindowHandle& handle, const int2& pos)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end()) return;
		auto* win = (*it).second;
		SDL_SetWindowPosition(win, pos.x, pos.y);
	}
	void* PlatformWindows::GetWindowRawHandle(const WindowHandle& handle)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end()) return nullptr;
		auto* win = (*it).second;
		
		auto properties = SDL_GetWindowProperties(win);
		return SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
	}

	void PlatformWindows::SubscribeToSytemEvents(std::function<void(void*)> func)
	{
		impl->systemEventCallbacks.emplace_back(func);
	}
}