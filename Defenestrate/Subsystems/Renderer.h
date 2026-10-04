#pragma once
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"

namespace Defenestrate
{
	class Renderer
	{
	public:
		Renderer() = default;
		DISABLE_COPY_MOVE(Renderer);
		~Renderer() = default;

	public:
		virtual void Init() = 0;
		virtual void StartFrame() = 0;
		virtual void Update() = 0;
		virtual void EndFrame() = 0;

		virtual void Shutdown() = 0;
	};
}