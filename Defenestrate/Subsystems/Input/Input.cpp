#include "Input.h"
#include <SDL3/SDL.h>
#include <Defenestrate/Core/Core.h>

namespace Defenestrate
{
	void Input::Init()
	{
		DFS_INFO("Initialising Input...");
		down = {};
		down.reset();
		pressed = {};
		pressed.reset();

		auto platform = Core::serviceLocator.Get<Platform>();
		platform->SubscribeToSytemEvents(std::bind(&Input::CheckEvent, this, std::placeholders::_1));

		SDL_WarpMouseGlobal(0.f, 0.f);
		DFS_INFO("Input initialised succesfully!");
	}

	void Input::Shutdown()
	{
		DFS_INFO("Input shutting down...");
		DFS_INFO("Success!");
	}

	void Input::CheckEvent(void* event)
	{
		if (blockInput) return;

		SDL_Event e = *reinterpret_cast<SDL_Event*>(event);

		// KEYBOARD EVENT
		if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP )
		{
			const auto& ke = e.key;
			const auto k = SDLtoKey(ke.key);
			const size_t i = static_cast<size_t> (k);

			if (ke.type == SDL_EVENT_KEY_UP)  // key up
			{
				down[i] = false;
				pressed[i] = false;

				keyupEvents[k]();
			}
			else if (ke.repeat) // key down
			{ 
				down[i] = true; // key is down
				pressed[i] = false; // unset pressed, its now being held

				keydownEvents[k]();
			}
			else if (!pressed[i] && !down[i]) // key pressed
			{
				pressed[i] = true; // key is pressed
				down[i] = true; // key is down

				keypressEvents[k]();
				keydownEvents[k]();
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
				mouseDelta = { m.xrel, m.yrel };
				int2 windowPos = {};
				SDL_GetWindowPosition(SDL_GetWindowFromID(m.windowID),&windowPos.x, &windowPos.y);
				mousePos = windowPos;
				mousePos += float2(m.x, m.y);

				onMouseMoved(mousePos, mouseDelta);
			}
				break;
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			{
				const auto& m = e.button;
				mouseButtons |= 1 << m.button;

				if (m.button == SDL_BUTTON_LEFT) onLeftClick();
				else if (m.button == SDL_BUTTON_RIGHT) onRightClick();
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
		return sdl < KeyCombo::Size ? static_cast<Key>(sdl) : Key::UNKNOWN;
	}

	bool Input::IsDown(const KeyCombo& key)const
	{
		const auto& b = key.Bits();
		return b.any() && (down & b) == b; // all keys held
	}
	bool Input::IsPressed(const KeyCombo& key)const
	{
		const auto& b = key.Bits();
		// whole combo held and at least one key went down this frame
		return b.any() && (down & b) == b && (pressed & b).any();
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
		SDL_GetGlobalMouseState(&mousePos.x, &mousePos.y);
		return mousePos;
	}
	int Input::Scroll() const
	{
		return scroll;
	}
	void Input::SubscribeToKeypress(Key key, std::function<void()> callback, KeyState state)
	{
		switch (state)
		{
		case Defenestrate::KeyState::UP:
			keyupEvents[key] += callback;
			return;
		case Defenestrate::KeyState::DOWN:
			keydownEvents[key] += callback;
			return;
		case Defenestrate::KeyState::PRESSED:
			keypressEvents[key] += callback;
			return;
		}
	}
	void Input::UnSubscribeFromKeypress(Key key, std::function<void()> callback, KeyState state)
	{
		switch (state)
		{
		case Defenestrate::KeyState::UP:
			keyupEvents[key] -= callback;
			return;
		case Defenestrate::KeyState::DOWN:
			keydownEvents[key] -= callback;
			return;
		case Defenestrate::KeyState::PRESSED:
			keypressEvents[key] -= callback;
			return;
		}
	}
}