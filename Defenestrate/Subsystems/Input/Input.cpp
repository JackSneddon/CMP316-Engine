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
		if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP )
		{
			const auto& ke = e.key;
			const auto k = SDLtoKey(ke.key);

			if (ke.type == SDL_EVENT_KEY_UP)  // key up
			{
				down &= ~k;
				pressed &= ~k;
			}
			else if (ke.repeat) // key down
			{ 
				down |= k; // key is down
				pressed ^= k; // unset pressed, its now being held
			}
			else // key pressed
			{
				pressed |= k; // key is pressed
			}
		}

		// MOUSE EVENT
		if (e.type >= SDL_EVENT_MOUSE_MOTION && e.type <= SDL_EVENT_MOUSE_WHEEL)
		{
			switch (e.type)
			{
			case SDL_EVENT_MOUSE_MOTION:
				const auto& m = e.motion;
				
				break;
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
				break;
			case SDL_EVENT_MOUSE_BUTTON_UP:
				break;
			case SDL_EVENT_MOUSE_WHEEL:
				break;
			}
		}
	}
	Key Input::SDLtoKey(uint32_t sdl)const
	{
		return (Key)(1 << sdl);
	}

	bool Input::IsDown(const Key& key)const
	{
		return (bool)(down & key);
	}
	bool Input::IsPressed(const Key& key)const
	{
		return (bool)(pressed & key);
	}
	bool Input::LeftClick() const
	{
		return false;
	}
	bool Input::RightClick() const
	{
		return false;
	}
	float2 Input::MouseDelta() const
	{
		return float2();
	}
	float2 Input::MousePos() const
	{
		return float2();
	}
	float Input::Scroll() const
	{
		return 0.0f;
	}
}