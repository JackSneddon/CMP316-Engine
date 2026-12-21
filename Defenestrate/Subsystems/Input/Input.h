#pragma once
#include <Defenestrate/common.h>
#include <Defenestrate/types.h>
#include <Defenestrate/macros.h>
#include <Defenestrate/Core/Event.h>
#include <bitset>
#define DFS_INPUT Defenestrate::Core::serviceLocator.Get<Defenestrate::Input>()
namespace Defenestrate
{
	enum class Key : uint8_t
	{
		UNKNOWN = 0 /**< 0 */,
		RETURN  =  0x0000000du /**< '\r' */,
		ESCAPE  =  0x0000001bu /**< '\x1B' */,
		BACKSPACE  =0x00000008u /**< '\b' */,
		TAB     =  0x00000009u /**< '\t' */,
		SPACE   =  0x00000020u /**< ' ' */,
		EXCLAIM =  0x00000021u /**< '!' */,
		DBLAPOSTROPHE =  0x00000022u /**< '"' */,
		HASH    =  0x00000023u /**< '#' */,
		DOLLAR  =  0x00000024u /**< '$' */,
		PERCENT =  0x00000025u /**< '%' */,
		AMPERSAND  =0x00000026u /**< '&' */,
		APOSTROPHE =0x00000027u /**< '\'' */,
		LEFTPAREN  =0x00000028u /**< '(' */,
		RIGHTPAREN =0x00000029u /**< ')' */,
		ASTERISK   =0x0000002au /**< '*' */,
		PLUS    =  0x0000002bu /**< '+' */,
		COMMA   =  0x0000002cu /**< ',' */,
		MINUS   =  0x0000002du /**< '-' */,
		PERIOD  =  0x0000002eu /**< '.' */,
		SLASH   =  0x0000002fu /**< '/' */,
		ZERO       =  0x00000030u /**< '0' */,
		ONE       =  0x00000031u /**< '1' */,
		TWO       =  0x00000032u /**< '2' */,
		THREE       =  0x00000033u /**< '3' */,
		FOUR       =  0x00000034u /**< '4' */,
		FIVE       =  0x00000035u /**< '5' */,
		SIX       =  0x00000036u /**< '6' */,
		SEVEN       =  0x00000037u /**< '7' */,
		EIGHT       =  0x00000038u /**< '8' */,
		NINE       =  0x00000039u /**< '9' */,
		COLON   =  0x0000003au /**< ':' */,
		SEMICOLON  =0x0000003bu /**< ';' */,
		LESS    =  0x0000003cu /**< '<' */,
		EQUALS  =  0x0000003du /**< '=' */,
		GREATER =  0x0000003eu /**< '>' */,
		QUESTION   =0x0000003fu /**< '?' */,
		AT      =  0x00000040u /**< '@' */,
		LEFTBRACKET=0x0000005bu /**< '[' */,
		BACKSLASH  =0x0000005cu /**< '\\' */,
		RIGHTBRACKET =  0x0000005du /**< ']' */,
		CARET   =  0x0000005eu /**< '^' */,
		UNDERSCORE =0x0000005fu /**< '_' */,
		GRAVE   =  0x00000060u /**< '`' */,
		A       =  0x00000061u /**< 'a' */,
		B       =  0x00000062u /**< 'b' */,
		C       =  0x00000063u /**< 'c' */,
		D       =  0x00000064u /**< 'd' */,
		E       =  0x00000065u /**< 'e' */,
		F       =  0x00000066u /**< 'f' */,
		G       =  0x00000067u /**< 'g' */,
		H       =  0x00000068u /**< 'h' */,
		I       =  0x00000069u /**< 'i' */,
		J       =  0x0000006au /**< 'j' */,
		K       =  0x0000006bu /**< 'k' */,
		L       =  0x0000006cu /**< 'l' */,
		M       =  0x0000006du /**< 'm' */,
		N       =  0x0000006eu /**< 'n' */,
		O       =  0x0000006fu /**< 'o' */,
		P       =  0x00000070u /**< 'p' */,
		Q       =  0x00000071u /**< 'q' */,
		R       =  0x00000072u /**< 'r' */,
		S       =  0x00000073u /**< 's' */,
		T       =  0x00000074u /**< 't' */,
		U       =  0x00000075u /**< 'u' */,
		V       =  0x00000076u /**< 'v' */,
		W       =  0x00000077u /**< 'w' */,
		X       =  0x00000078u /**< 'x' */,
		Y       =  0x00000079u /**< 'y' */,
		Z       =  0x0000007au /**< 'z' */,
		LEFTBRACE  =0x0000007bu /**< '{' */,
		PIPE    =  0x0000007cu /**< '|' */,
		RIGHTBRACE =0x0000007du /**< '}' */,
		TILDE   =  0x0000007eu /**< '~' */,
		DEL =  0x0000007fu /**< '\x7F' */,
		PLUSMINUS  =0x000000b1u /**< '\xB1' */
	};
	ENUM_CLASS_BITWISE_OPERATORS(Key);;;;;;

	enum class KeyState
	{
		UP,
		DOWN,
		PRESSED
	};

	class KeyCombo
	{
	public:
		static constexpr size_t Size = 256;

		KeyCombo() = default;
		KeyCombo(Key k)
		{
			if (k != Key::UNKNOWN) bits.set(static_cast<size_t>(k));
		}

		KeyCombo& operator|=(const KeyCombo& o) { bits |= o.bits; return *this; }
		friend KeyCombo operator|(KeyCombo a, const KeyCombo& b) { a |= b; return a; }

		const std::bitset<Size>& Bits() const { return bits; }
	private:
		std::bitset<Size> bits;
	};

	class Input
	{
		friend class Core;
		friend class Platform;
		friend class Editor;
	public:
		Input() = default;
		~Input() = default;
	protected:
		void Init();
		void Shutdown();

		void CheckEvent(void* event);

		Key SDLtoKey(uint32_t sdl)const;

		void SetBlockInput(bool flag) { blockInput = flag; }
	public:
		
// -=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=- FIRST LAYER INPUTS -=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-
		/// <summary>
		/// Checks if the given key/combo is held down.
		/// </summary>
		/// <param name="key">key/combo</param>
		/// <returns>true if held down</returns>
		bool IsDown(const KeyCombo& key) const;
		/// <summary>
		/// Checks if the given key/combo has just been pressed.
		/// </summary>
		/// <param name="key">key/combo</param>
		/// <returns>true if just pressed</returns>
		bool IsPressed(const KeyCombo& key) const;
		/// <summary>
		/// Check if left click is pressed.
		/// </summary>
		/// <returns>true if left clicked</returns>
		bool LeftClick() const;
		/// <summary>
		/// Check if right click is pressed.
		/// </summary>
		/// <returns>true if right clicked</returns>
		bool RightClick() const;
		/// <summary>
		/// Checks if the given mouse button index is pressed.
		/// </summary>
		/// <param name="button">button index</param>
		/// <returns>true if pressed</returns>
		bool MouseButton(const uint16_t& button) const;
		/// <summary>
		/// Mouse movement difference from last frame.
		/// </summary>
		/// <returns>Delta</returns>
		float2 MouseDelta() const;
		/// <summary>
		/// Position of the mouse relative to the current window.
		/// </summary>
		/// <returns>Mouse Position</returns>
		float2 MousePos() const;
		/// <summary>
		/// Mouse scroll in signed ticks.
		/// </summary>
		/// <returns>scroll in signed ticks.</returns>
		int Scroll() const;

	private:
		std::bitset<KeyCombo::Size> down;
		std::bitset<KeyCombo::Size> pressed;

		mutable float2 mousePos;
		float2 mouseDelta;
		uint16_t mouseButtons;
		int scroll;

// -=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=- SECOND LAYER INPUTS -=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-
	public:
		/// <summary>
		/// Subscribes a function to be called when a key is pressed.
		/// </summary>
		/// <param name="key">Key to sub to.</param>
		/// <param name="callback">Function to subscribe</param>
		void SubscribeToKeypress(Key key, std::function<void()> callback, KeyState state = KeyState::PRESSED);
		/// <summary>
		/// Unsubscribes a function from a keypress event.
		/// </summary>
		/// <param name="key">Key to unsub from.</param>
		/// <param name="callback">Function to unsub.</param>
		void UnSubscribeFromKeypress(Key key, std::function<void()> callback, KeyState state = KeyState::PRESSED);
	public:
		/// <summary>
		/// Event called when mouse moves.
		/// Provides subscribed callbacks with mouse position and delta respectively.
		/// </summary>
		Event <float2, float2> onMouseMoved;
		/// <summary>
		/// Event called on left click.
		/// </summary>
		Event<> onLeftClick;
		/// <summary>
		/// Event called on right click.
		/// </summary>
		Event<> onRightClick;
	private:
		std::map<Key, Event<>> keypressEvents;
		std::map<Key, Event<>> keydownEvents;
		std::map<Key, Event<>> keyupEvents;
		
		bool blockInput = false;
	};
}