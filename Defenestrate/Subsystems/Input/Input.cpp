#include "Input.h"
#include <SDL3/SDL.h>

namespace Defenestrate
{
	void Input::Init()
	{
		DFS_INFO("Initialising Input...");
		keyboardState = Key::UNKNOWN;
		DFS_INFO("Input initialised succesfully!");
	}

	void Input::Shutdown()
	{
		DFS_INFO("Input shutting down...");
		DFS_INFO("Success!");
	}

	void Input::CheckEvent(void* event)
	{
		SDL_Event e = *reinterpret_cast<SDL_Event*>(event);

		// KEYBOARD EVENT
		if (e.type & 0x300 && e.type <= 0x302)
		{
			auto& ke = e.key;
			if (ke.type & 1) //key up
			{
				keyboardState ^= SDLtoKey(ke.key);
			}
			else { // key down
				keyboardState |= SDLtoKey(ke.key);
			}
			

		}

		// MOUSE EVENT
		if (e.type & 0x400)
		{
			
		}
	}
	Key Input::SDLtoKey(uint32_t sdl)
	{
		return (Key)(1 << sdl);
	}

	bool Input::IsDown(const Key& key)
	{
		return (bool)(keyboardState & key);
	}
	bool Input::IsPressed(const Key& key)
	{
		return false;
	}
	bool Input::IsUp(const Key& key)
	{
		return false;
	}
}