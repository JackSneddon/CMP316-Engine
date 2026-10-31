#include "Input.h"
#include <SDL3/SDL.h>
#include <Defenestrate/Core/Core.h>

namespace Defenestrate
{
	void Input::Init()
	{
		DFS_INFO("Initialising Input...");
		down = Key::UNKNOWN;
		pressed = Key::UNKNOWN;
		auto& platform = Core::serviceLocator.Get<Platform>();
		platform->SubscribeToSytemEvents((std::bind(&Input::CheckEvent, this, std::placeholders::_1));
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
			{
				const auto& m = e.motion;
				mousePos = { m.x, m.y };
				mouseDelta = { m.xrel, m.yrel };
			}
				break;
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			{
				const auto& m = e.button;
				mouseButtons |= 1 << m.button;
			}
				break;
			case SDL_EVENT_MOUSE_BUTTON_UP:
			{
				const auto& m = e.button;
				mouseButtons &= ~(1 << m.button);
			}
				break;
			case SDL_EVENT_MOUSE_WHEEL:
			{
				const auto& m = e.wheel;
				scroll = m.mouse_y;
			}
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
		return (bool)(mouseButtons & (1 << SDL_BUTTON_LEFT));
	}
	bool Input::RightClick() const
	{
		return (bool)(mouseButtons & (1 << SDL_BUTTON_RIGHT));
	}
	bool Input::MouseButton(const uint16_t& button) const
	{
		return (bool)(mouseButtons & (1 << button));
	}
	float2 Input::MouseDelta() const
	{
		return mouseDelta;
	}
	float2 Input::MousePos() const
	{
		return mousePos;
	}
	int Input::Scroll() const
	{
		return scroll;
	}
}