#include "PlatformWindows.h"
#include <SDL3/SDL.h>

namespace Defenestrate
{
	struct PlatformWindows::Impl
	{
		std::map<WindowHandle, SDL_Window*> windowRegistry;
	};

	PlatformWindows::PlatformWindows() : impl(std::make_unique<Impl>())
	{
	}

	PlatformWindows::~PlatformWindows() = default;

	bool PlatformWindows::Init(const EngineConfig& conf)
	{
		if (init) return false; //only init once ever
		init = true;
		//impl = std::make_unique<Impl>();

		if(!SDL_Init(SDL_INIT_VIDEO))
		{
			std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
			return false;
		}


	}

	void PlatformWindows::Update()
	{
	}

	void PlatformWindows::PollEvents()
	{
	}

	float PlatformWindows::GetDeltaTime()
	{
		return 0.0f;
	}

	float PlatformWindows::GetFixedTimestep()
	{
		return 0.0f;
	}

	WindowHandle PlatformWindows::CreateWindow(const WindowDesc& desc)
	{
		auto* win = SDL_CreateWindow(desc.title, desc.dimensions.x, desc.dimensions.y, 0);
		if (!win) assert(1 == 0); // TODO: Replace with proper handling!!!!!!!!!!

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
}