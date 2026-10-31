#pragma once
#include <Defenestrate/common.h>
#include <Defenestrate/types.h>
#include <Defenestrate/macros.h>

#include <bitset>

namespace Defenestrate
{
	enum class Key : uint8_t
	{
		UNKNOWN = 0 /**< 0 */,
		RETURN  = 1 << 0x0000000du /**< '\r' */,
		ESCAPE  = 1 << 0x0000001bu /**< '\x1B' */,
		BACKSPACE  =1<<0x00000008u /**< '\b' */,
		TAB     = 1 << 0x00000009u /**< '\t' */,
		SPACE   = 1 << 0x00000020u /**< ' ' */,
		EXCLAIM = 1 << 0x00000021u /**< '!' */,
		DBLAPOSTROPHE = 1 << 0x00000022u /**< '"' */,
		HASH    = 1 << 0x00000023u /**< '#' */,
		DOLLAR  = 1 << 0x00000024u /**< '$' */,
		PERCENT = 1 << 0x00000025u /**< '%' */,
		AMPERSAND  =1<<0x00000026u /**< '&' */,
		APOSTROPHE =1<<0x00000027u /**< '\'' */,
		LEFTPAREN  =1<<0x00000028u /**< '(' */,
		RIGHTPAREN =1<<0x00000029u /**< ')' */,
		ASTERISK   =1<<0x0000002au /**< '*' */,
		PLUS    = 1 << 0x0000002bu /**< '+' */,
		COMMA   = 1 << 0x0000002cu /**< ',' */,
		MINUS   = 1 << 0x0000002du /**< '-' */,
		PERIOD  = 1 << 0x0000002eu /**< '.' */,
		SLASH   = 1 << 0x0000002fu /**< '/' */,
		ZERO       = 1 << 0x00000030u /**< '0' */,
		ONE       = 1 << 0x00000031u /**< '1' */,
		TWO       = 1 << 0x00000032u /**< '2' */,
		THREE       = 1 << 0x00000033u /**< '3' */,
		FOUR       = 1 << 0x00000034u /**< '4' */,
		FIVE       = 1 << 0x00000035u /**< '5' */,
		SIX       = 1 << 0x00000036u /**< '6' */,
		SEVEN       = 1 << 0x00000037u /**< '7' */,
		EIGHT       = 1 << 0x00000038u /**< '8' */,
		NINE       = 1 << 0x00000039u /**< '9' */,
		COLON   = 1 << 0x0000003au /**< ':' */,
		SEMICOLON  =1<<0x0000003bu /**< ';' */,
		LESS    = 1 << 0x0000003cu /**< '<' */,
		EQUALS  = 1 << 0x0000003du /**< '=' */,
		GREATER = 1 << 0x0000003eu /**< '>' */,
		QUESTION   =1<<0x0000003fu /**< '?' */,
		AT      = 1 << 0x00000040u /**< '@' */,
		LEFTBRACKET=1<<0x0000005bu /**< '[' */,
		BACKSLASH  =1<<0x0000005cu /**< '\\' */,
		RIGHTBRACKET = 1 << 0x0000005du /**< ']' */,
		CARET   = 1 << 0x0000005eu /**< '^' */,
		UNDERSCORE =1<<0x0000005fu /**< '_' */,
		GRAVE   = 1 << 0x00000060u /**< '`' */,
		A       = 1 << 0x00000061u /**< 'a' */,
		B       = 1 << 0x00000062u /**< 'b' */,
		C       = 1 << 0x00000063u /**< 'c' */,
		D       = 1 << 0x00000064u /**< 'd' */,
		E       = 1 << 0x00000065u /**< 'e' */,
		F       = 1 << 0x00000066u /**< 'f' */,
		G       = 1 << 0x00000067u /**< 'g' */,
		H       = 1 << 0x00000068u /**< 'h' */,
		I       = 1 << 0x00000069u /**< 'i' */,
		J       = 1 << 0x0000006au /**< 'j' */,
		K       = 1 << 0x0000006bu /**< 'k' */,
		L       = 1 << 0x0000006cu /**< 'l' */,
		M       = 1 << 0x0000006du /**< 'm' */,
		N       = 1 << 0x0000006eu /**< 'n' */,
		O       = 1 << 0x0000006fu /**< 'o' */,
		P       = 1 << 0x00000070u /**< 'p' */,
		Q       = 1 << 0x00000071u /**< 'q' */,
		R       = 1 << 0x00000072u /**< 'r' */,
		S       = 1 << 0x00000073u /**< 's' */,
		T       = 1 << 0x00000074u /**< 't' */,
		U       = 1 << 0x00000075u /**< 'u' */,
		V       = 1 << 0x00000076u /**< 'v' */,
		W       = 1 << 0x00000077u /**< 'w' */,
		X       = 1 << 0x00000078u /**< 'x' */,
		Y       = 1 << 0x00000079u /**< 'y' */,
		Z       = 1 << 0x0000007au /**< 'z' */,
		LEFTBRACE  =1<<0x0000007bu /**< '{' */,
		PIPE    = 1 << 0x0000007cu /**< '|' */,
		RIGHTBRACE =1<<0x0000007du /**< '}' */,
		TILDE   = 1 << 0x0000007eu /**< '~' */,
		DEL = 1 << 0x0000007fu /**< '\x7F' */,
		PLUSMINUS  =1<<0x000000b1u /**< '\xB1' */
	};
	ENUM_CLASS_BITWISE_OPERATORS(Key)

	class Input
	{
		friend class Core;
	public:
		~Input() = default;
	protected:
		Input() = default;
		void Init();
		void Shutdown();

		void CheckEvent(void* event);

		Key SDLtoKey(uint32_t sdl)const;

	public:
		/// <summary>
		/// Checks if the given key/combo is held down.
		/// </summary>
		/// <param name="key">key/combo</param>
		/// <returns>true if held down</returns>
		bool IsDown(const Key& key) const;
		/// <summary>
		/// Checks if the given key/combo has just been pressed.
		/// </summary>
		/// <param name="key">key/combo</param>
		/// <returns>true if just pressed</returns>
		bool IsPressed(const Key& key) const;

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
		Key down;
		Key pressed;

		float2 mousePos;
		float2 mouseDelta;
		uint16_t mouseButtons;
		int scroll;
	};
}