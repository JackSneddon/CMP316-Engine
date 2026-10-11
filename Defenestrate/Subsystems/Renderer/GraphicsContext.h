#pragma once
#include "Defenestrate/common.h"

namespace Defenestrate
{
	class GraphicsContext
	{
	public:
		virtual ~GraphicsContext() = default;

		virtual void Init() = 0;
		virtual void SwapBuffers() = 0;

		static std::shared_ptr<GraphicsContext> CreateContext();
	};

}