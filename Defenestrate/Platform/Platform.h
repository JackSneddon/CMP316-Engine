#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include <stdint.h>

namespace Defenestrate
{
	using WindowHandle = uint32_t;

	struct WindowDesc
	{
		char* title;
		int width;
		int height;
	};

	class Platform
	{
		friend class Core;
	public:
		Platform();
		DISABLE_COPY_MOVE(Platform)
		~Platform() = default;

	protected:
		virtual void Update() = 0;
		virtual void PollEvents() = 0;
	public:
		virtual float GetDeltaTime() = 0;
		virtual float GetFixedTimestep() = 0;

	public: // Window management
		virtual WindowHandle CreateWindow(const WindowDesc& desc) = 0;
		virtual void MoveWindow(const WindowHandle& handle, const float2& dir) = 0;
		virtual void MoveWindowTo(const WindowHandle& handle, const float2& pos) = 0;

	};
}