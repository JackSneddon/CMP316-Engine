#include "PlatformWindows.h"
#include "Defenestrate/Core/Core.h"
#include <SDL3/SDL.h>

namespace Defenestrate
{
	struct PlatformWindows::Impl
	{
		std::map<WindowHandle, SDL_Window*> windowRegistry;

		std::vector<std::pair<WindowHandle, int2>> winMoveRequests;
		std::vector<std::pair<WindowHandle, int2>> winMoveToRequests;
		std::vector<WindowHandle> winDeleteRequests;
	};

	PlatformWindows::PlatformWindows() = default;
	PlatformWindows::~PlatformWindows() = default;

	static bool SDLCALL LiveRedrawWatch(void* userdata, SDL_Event* event)
	{
		static bool alreadyInProgress = false;
		if (event->type == SDL_EVENT_WINDOW_EXPOSED && !alreadyInProgress)
		{
			alreadyInProgress = true;
			(*((std::function<void()>*)userdata))();
			alreadyInProgress = false;
		}

		return true;
	}

	bool PlatformWindows::Init(const EngineConfig& conf)
	{
		if (init) return false; //only init once ever
		init = true;

		if(SDL_Init(SDL_INIT_VIDEO)<0)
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

		systemEventCallbacks.clear();
		DFS_INFO("Success!");
	}

	void PlatformWindows::Update()
	{
		for (auto& r : impl->winMoveRequests)
		{
			MoveWindowInternal(r.first, r.second);
		}

		for (auto& r : impl->winMoveToRequests)
		{
			MoveWindowToInternal(r.first, r.second);
		}

		for (auto& r : impl->winDeleteRequests)
		{
			DeleteWindowInternal(r);
		}

		impl->winMoveRequests.clear();
		impl->winMoveToRequests.clear();
		impl->winDeleteRequests.clear();
	}

	void PlatformWindows::PollEvents()
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			// do stuff
			for (auto& callback : systemEventCallbacks) callback(&event);
		}
	}

	void PlatformWindows::SetOnWindowMoveCallback(std::function<void()> func)
	{
		windowMoveCallback = func;
		SDL_AddEventWatch(LiveRedrawWatch, &windowMoveCallback);
	}

	float PlatformWindows::GetDeltaTime()
	{
		return deltaTime;
	}

	void PlatformWindows::CalculateDeltaTime()
	{
		auto now = Clock::now();
		deltaTime = std::chrono::duration<double>(now - previousTime).count();
		previousTime = now;
		timeAccumulator += deltaTime;

		static double a = 0;
		a += deltaTime;
		//DFS_WARN("DT: %f, ACC: %f", deltaTime, a);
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

	float PlatformWindows::GetFPS()
	{
		return 1.0 / deltaTime;
	}

	WindowHandle PlatformWindows::MakeWindow(const WindowDesc& desc)
	{
		char* title = new char[desc.title.size()];
		strcpy(title, desc.title.c_str());
		auto* win = SDL_CreateWindow(title, desc.dimensions.x, desc.dimensions.y, 0);
		DFS_ASSERT(win) // if the window doesn't get made then break

		WindowHandle handle = static_cast<WindowHandle>(hasher(desc.title));
		// avoid hash collisions
		while (impl->windowRegistry.contains(handle))
		{
			handle++;
		}
		impl->windowRegistry[handle] = win;
		return handle;
	}

	void PlatformWindows::DeleteWindow(const WindowHandle& handle)
	{
		impl->winDeleteRequests.push_back(handle);
	}

	void PlatformWindows::MoveWindow(const WindowHandle& handle, const int2& dir)
	{
		impl->winMoveRequests.push_back({ handle,dir });
	}

	void PlatformWindows::MoveWindowTo(const WindowHandle& handle, const int2& pos)
	{
		impl->winMoveToRequests.push_back({ handle,pos });
	}

	int2 PlatformWindows::GetWindowPos(const WindowHandle& handle)
	{
		if (!impl->windowRegistry.contains(handle))
		{
			DFS_WARN("Attempted to get desktop coords with an invalid window!");
			return uint2();
		}

		int2 p = {};
		SDL_GetWindowPosition(impl->windowRegistry[handle], &p.x, &p.y);
		return p;
	}

	void* PlatformWindows::GetWindowRawHandle(const WindowHandle& handle)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end()) return nullptr;
		auto* win = (*it).second;
		
		auto properties = SDL_GetWindowProperties(win);
		return SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
	}

	uint2 PlatformWindows::WorldToDesktopCoords(const float3& world, const matrix& view, const matrix& proj)
	{
		float2 display = GetDesktopSize();

		float4 world4 = { world.x,world.y,world.z, 1.f };
		float4 clip = proj * (view * world4);
		clip /= clip.w;

		int2 desktop =
		{
			((clip.x + 1.f) * 0.5f) * display.x,
			((1.f - clip.y) * 0.5f) * display.y 
		};

		return desktop;
	}

	float2 PlatformWindows::DesktopToWorldCoords(const float2& desktop, const matrix& view, const matrix& proj)
	{

		auto display = GetDesktopSize();
		float2 NDC = {
			((2.f * desktop.x) / display.x) - 1.f,
			1.f - ((2.f * desktop.y) / display.y)
		};

		float4 clip = { NDC.x, NDC.y, 1.f, 1.f };
		float4 world = glm::inverse((proj * view)) * clip;

		world /= world.w;

		return { world.x, world.y };
	}

	void PlatformWindows::SubscribeToSytemEvents(std::function<void(void*)> func)
	{
		systemEventCallbacks.emplace_back(func);
	}

	void PlatformWindows::MoveWindowInternal(const WindowHandle& handle, const int2& dir)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end()) return;
		auto* win = (*it).second;

		int2 p = {};
		SDL_GetWindowPosition(win, &p.x, &p.y);
		p += dir;

		SDL_SetWindowPosition(win, p.x, p.y);
	}

	void PlatformWindows::MoveWindowToInternal(const WindowHandle& handle, const int2& pos)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end()) return;
		auto* win = (*it).second;
		int2 out = {};

		SDL_GetWindowPosition(win, &out.x, &out.y);
		if (out == pos) return;

		// move window
		SDL_SetWindowPosition(win, pos.x, pos.y);
	}
	void PlatformWindows::DeleteWindowInternal(const WindowHandle& handle)
	{
		auto it = impl->windowRegistry.find(handle);
		if (it == impl->windowRegistry.end())
		{
			DFS_ERROR("Tried to delete a window that wasn't in the registry.");
			return;
		}

		SDL_DestroyWindow((*it).second);
		impl->windowRegistry.erase(handle);
	}
}